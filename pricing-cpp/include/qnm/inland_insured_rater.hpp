// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland insured inputs as supplied by the quoting front ends.
struct InlandInsuredInput {
    std::string insured_no{};
    std::string inland_ref{};
    int priority{};
    std::string settlement_date{};
    std::string created_ts{};
    bool approved_flag{};
    double tax_amount{};
    double net_amount{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string contact_email{};
    double gross_amount{};
};

/// InlandInsuredRater extracts inland insured when the vessel changes flag.
class InlandInsuredRater {
public:
    explicit InlandInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandInsuredInput& in) const;
    double rateCommissionForTerm(const InlandInsuredInput& in) const;
    double rateSurchargeByClass(const InlandInsuredInput& in) const;
    double rateCommissionForPeril(const InlandInsuredInput& in) const;
    double rateDiscountByRoute(const InlandInsuredInput& in) const;
    double rateLoadingForPeril(const InlandInsuredInput& in) const;
    double rateLoadingForTerm(const InlandInsuredInput& in) const;
    double rateBrokerageByClass(const InlandInsuredInput& in) const;
    double rateCommission(const InlandInsuredInput& in) const;
    std::vector<std::string> validate(const InlandInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
