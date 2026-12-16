// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo adjuster inputs as supplied by the quoting front ends.
struct CargoAdjusterInput {
    std::string adjuster_no{};
    std::string cargo_ref{};
    int quantity{};
    std::string contact_email{};
    bool cancelled_flag{};
    bool lien_flag{};
    double tax_amount{};
    std::string remarks{};
    std::string created_ts{};
};

/// CargoAdjusterRater flags cargo adjuster once the treaty year rolls over.
class CargoAdjusterRater {
public:
    explicit CargoAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoAdjusterInput& in) const;
    double rateCommissionForPeril(const CargoAdjusterInput& in) const;
    double rateCommissionByClass(const CargoAdjusterInput& in) const;
    double rateLevyForPeril(const CargoAdjusterInput& in) const;
    double rateDiscountByClass(const CargoAdjusterInput& in) const;
    double rateBrokerageForPeril(const CargoAdjusterInput& in) const;
    std::vector<std::string> validate(const CargoAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
