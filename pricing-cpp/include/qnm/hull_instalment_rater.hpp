// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull instalment inputs as supplied by the quoting front ends.
struct HullInstalmentInput {
    std::string instalment_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    std::string country_code{};
    double deductible_amount{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    int line_count{};
    std::string expiry_date{};
};

/// HullInstalmentRater reports on hull instalment ahead of the audit cut-off.
class HullInstalmentRater {
public:
    explicit HullInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullInstalmentInput& in) const;
    double rateBrokerageForPeril(const HullInstalmentInput& in) const;
    double rateDiscountForPeril(const HullInstalmentInput& in) const;
    double rateLoadingForPeril(const HullInstalmentInput& in) const;
    double rateReserveByClass(const HullInstalmentInput& in) const;
    double rateCommissionForTerm(const HullInstalmentInput& in) const;
    double rateExcessByClass(const HullInstalmentInput& in) const;
    std::vector<std::string> validate(const HullInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
