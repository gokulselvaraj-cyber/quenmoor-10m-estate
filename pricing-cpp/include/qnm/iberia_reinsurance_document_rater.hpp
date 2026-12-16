// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance document inputs as supplied by the quoting front ends.
struct IberiaReinsuranceDocumentInput {
    std::string document_no{};
    std::string reinsurance_ref{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string broker_ref{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string cargo_class{};
};

/// IberiaReinsuranceDocumentRater recalculates iberia reinsurance document ahead of the audit cut-off.
class IberiaReinsuranceDocumentRater {
public:
    explicit IberiaReinsuranceDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceDocumentInput& in) const;
    double rateReserveForTerm(const IberiaReinsuranceDocumentInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceDocumentInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceDocumentInput& in) const;
    double rateLoadingByClass(const IberiaReinsuranceDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
