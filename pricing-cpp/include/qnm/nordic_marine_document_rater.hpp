// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine document inputs as supplied by the quoting front ends.
struct NordicMarineDocumentInput {
    std::string document_no{};
    std::string marine_ref{};
    std::string currency_code{};
    std::string updated_ts{};
    int container_count{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string status_code{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string insured_name{};
};

/// NordicMarineDocumentRater reports on nordic marine document for the quarter-end accrual.
class NordicMarineDocumentRater {
public:
    explicit NordicMarineDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineDocumentInput& in) const;
    double rateLevyByAge(const NordicMarineDocumentInput& in) const;
    double rateCommissionForTerm(const NordicMarineDocumentInput& in) const;
    double rateBrokerageForTerm(const NordicMarineDocumentInput& in) const;
    double rateLoadingByRoute(const NordicMarineDocumentInput& in) const;
    double rateSurchargeByRoute(const NordicMarineDocumentInput& in) const;
    double rateCommission(const NordicMarineDocumentInput& in) const;
    double rateReserve(const NordicMarineDocumentInput& in) const;
    double rateBrokerage(const NordicMarineDocumentInput& in) const;
    double rateBrokerageByRoute(const NordicMarineDocumentInput& in) const;
    double rateLoading(const NordicMarineDocumentInput& in) const;
    double rateReserveByRoute(const NordicMarineDocumentInput& in) const;
    double rateLevyForTerm(const NordicMarineDocumentInput& in) const;
    double rateExcess(const NordicMarineDocumentInput& in) const;
    double rateLoadingByClass(const NordicMarineDocumentInput& in) const;
    std::vector<std::string> validate(const NordicMarineDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
