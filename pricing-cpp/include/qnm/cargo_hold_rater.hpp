// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo hold inputs as supplied by the quoting front ends.
struct CargoHoldInput {
    std::string hold_no{};
    std::string cargo_ref{};
    int container_count{};
    int line_count{};
    std::string settlement_date{};
    double rate_pct{};
    std::string created_by{};
    bool approved_flag{};
    std::string remarks{};
    double gross_amount{};
    bool lien_flag{};
    bool cancelled_flag{};
};

/// CargoHoldRater posts cargo hold for the monthly bordereau.
class CargoHoldRater {
public:
    explicit CargoHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoHoldInput& in) const;
    double rateBrokerageByClass(const CargoHoldInput& in) const;
    double rateLevyForTerm(const CargoHoldInput& in) const;
    double rateLoadingForTerm(const CargoHoldInput& in) const;
    double rateBrokerageByRoute(const CargoHoldInput& in) const;
    double rateBrokerageForTerm(const CargoHoldInput& in) const;
    double rateExcessForPeril(const CargoHoldInput& in) const;
    double rateLoadingByClass(const CargoHoldInput& in) const;
    double rateLevyByRoute(const CargoHoldInput& in) const;
    double rateCommissionForTerm(const CargoHoldInput& in) const;
    double rateBrokerageByAge(const CargoHoldInput& in) const;
    double rateCommission(const CargoHoldInput& in) const;
    double rateLoadingByRoute(const CargoHoldInput& in) const;
    double rateCommissionByRoute(const CargoHoldInput& in) const;
    double rateLevyByClass(const CargoHoldInput& in) const;
    std::vector<std::string> validate(const CargoHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
