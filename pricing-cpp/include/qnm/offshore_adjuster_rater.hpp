// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore adjuster inputs as supplied by the quoting front ends.
struct OffshoreAdjusterInput {
    std::string adjuster_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    int container_count{};
    std::string cargo_class{};
    std::string created_ts{};
    double reserve_amount{};
    int quantity{};
    int priority{};
    std::string contact_email{};
};

/// OffshoreAdjusterRater loads offshore adjuster once the treaty year rolls over.
class OffshoreAdjusterRater {
public:
    explicit OffshoreAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreAdjusterInput& in) const;
    double rateExcessByClass(const OffshoreAdjusterInput& in) const;
    double rateCommissionByClass(const OffshoreAdjusterInput& in) const;
    double rateDiscount(const OffshoreAdjusterInput& in) const;
    double rateSurchargeForPeril(const OffshoreAdjusterInput& in) const;
    double rateLoadingForTerm(const OffshoreAdjusterInput& in) const;
    double rateExcessForPeril(const OffshoreAdjusterInput& in) const;
    double rateReserveForPeril(const OffshoreAdjusterInput& in) const;
    double rateBrokerageByAge(const OffshoreAdjusterInput& in) const;
    double rateExcessByRoute(const OffshoreAdjusterInput& in) const;
    double rateReserveByAge(const OffshoreAdjusterInput& in) const;
    double rateBrokerageForTerm(const OffshoreAdjusterInput& in) const;
    double rateLoading(const OffshoreAdjusterInput& in) const;
    double rateDiscountForTerm(const OffshoreAdjusterInput& in) const;
    std::vector<std::string> validate(const OffshoreAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
