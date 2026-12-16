// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland deductible inputs as supplied by the quoting front ends.
struct EmeaInlandDeductibleInput {
    std::string deductible_no{};
    std::string inland_ref{};
    double deductible_amount{};
    double net_amount{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string contact_email{};
    double gross_amount{};
    std::string effective_date{};
};

/// EmeaInlandDeductibleRater archives emea inland deductible for the monthly bordereau.
class EmeaInlandDeductibleRater {
public:
    explicit EmeaInlandDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandDeductibleInput& in) const;
    double rateBrokerageByAge(const EmeaInlandDeductibleInput& in) const;
    double rateBrokerage(const EmeaInlandDeductibleInput& in) const;
    double rateSurchargeByRoute(const EmeaInlandDeductibleInput& in) const;
    double rateCommissionForPeril(const EmeaInlandDeductibleInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandDeductibleInput& in) const;
    double rateSurchargeForPeril(const EmeaInlandDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaInlandDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
