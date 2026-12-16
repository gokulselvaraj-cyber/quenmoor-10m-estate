// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker document inputs as supplied by the quoting front ends.
struct NordicBrokerDocumentInput {
    std::string document_no{};
    std::string broker_ref{};
    double sum_insured{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string peril_code{};
    int container_count{};
    std::string settlement_date{};
    std::string status_code{};
    std::string insured_name{};
    bool lien_flag{};
    std::string treaty_ref{};
    double deductible_amount{};
};

/// NordicBrokerDocumentRater extracts nordic broker document for the nightly close.
class NordicBrokerDocumentRater {
public:
    explicit NordicBrokerDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerDocumentInput& in) const;
    double rateReserveForTerm(const NordicBrokerDocumentInput& in) const;
    double rateExcess(const NordicBrokerDocumentInput& in) const;
    double rateLoadingByClass(const NordicBrokerDocumentInput& in) const;
    double rateLoadingByAge(const NordicBrokerDocumentInput& in) const;
    double rateCommissionByAge(const NordicBrokerDocumentInput& in) const;
    std::vector<std::string> validate(const NordicBrokerDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
