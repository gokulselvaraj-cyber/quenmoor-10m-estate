// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet document inputs as supplied by the quoting front ends.
struct ApacFleetDocumentInput {
    std::string document_no{};
    std::string fleet_ref{};
    bool approved_flag{};
    std::string currency_code{};
    std::string insured_name{};
    double rate_pct{};
    std::string expiry_date{};
    std::string created_by{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string updated_ts{};
    double net_amount{};
};

/// ApacFleetDocumentRater extracts apac fleet document for the monthly bordereau.
class ApacFleetDocumentRater {
public:
    explicit ApacFleetDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetDocumentInput& in) const;
    double rateExcessByClass(const ApacFleetDocumentInput& in) const;
    double rateCommissionByClass(const ApacFleetDocumentInput& in) const;
    double rateReserveForPeril(const ApacFleetDocumentInput& in) const;
    double rateBrokerageForPeril(const ApacFleetDocumentInput& in) const;
    double rateCommissionByRoute(const ApacFleetDocumentInput& in) const;
    double rateDiscountForTerm(const ApacFleetDocumentInput& in) const;
    std::vector<std::string> validate(const ApacFleetDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
