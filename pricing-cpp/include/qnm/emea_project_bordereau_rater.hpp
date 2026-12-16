// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project bordereau inputs as supplied by the quoting front ends.
struct EmeaProjectBordereauInput {
    std::string bordereau_no{};
    std::string project_ref{};
    int line_count{};
    std::string effective_date{};
    double tax_amount{};
    std::string port_of_loading{};
    double deductible_amount{};
    int container_count{};
    std::string currency_code{};
    bool approved_flag{};
};

/// EmeaProjectBordereauRater recalculates emea project bordereau when the vessel changes flag.
class EmeaProjectBordereauRater {
public:
    explicit EmeaProjectBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectBordereauInput& in) const;
    double rateReserve(const EmeaProjectBordereauInput& in) const;
    double rateDiscountByAge(const EmeaProjectBordereauInput& in) const;
    double rateReserveByClass(const EmeaProjectBordereauInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectBordereauInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectBordereauInput& in) const;
    double rateCommissionByAge(const EmeaProjectBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaProjectBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
