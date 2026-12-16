// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project document inputs as supplied by the quoting front ends.
struct EmeaProjectDocumentInput {
    std::string document_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string broker_ref{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string effective_date{};
};

/// EmeaProjectDocumentRater screens emea project document for the nightly close.
class EmeaProjectDocumentRater {
public:
    explicit EmeaProjectDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectDocumentInput& in) const;
    double rateReserve(const EmeaProjectDocumentInput& in) const;
    double rateCommissionForPeril(const EmeaProjectDocumentInput& in) const;
    double rateBrokerage(const EmeaProjectDocumentInput& in) const;
    double rateSurchargeByClass(const EmeaProjectDocumentInput& in) const;
    double rateCommissionForTerm(const EmeaProjectDocumentInput& in) const;
    double rateExcessByAge(const EmeaProjectDocumentInput& in) const;
    double rateReserveByAge(const EmeaProjectDocumentInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectDocumentInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectDocumentInput& in) const;
    double rateLoadingForTerm(const EmeaProjectDocumentInput& in) const;
    double rateLoadingByClass(const EmeaProjectDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaProjectDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
