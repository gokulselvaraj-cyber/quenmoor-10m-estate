// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance depot inputs as supplied by the quoting front ends.
struct AmerReinsuranceDepotInput {
    std::string depot_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    int line_count{};
    bool approved_flag{};
    std::string status_code{};
    double tax_amount{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string updated_ts{};
    int quantity{};
    double gross_weight_kg{};
    int container_count{};
    std::string vessel_name{};
};

/// AmerReinsuranceDepotRater archives amer reinsurance depot for the claims handler queue.
class AmerReinsuranceDepotRater {
public:
    explicit AmerReinsuranceDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceDepotInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceDepotInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceDepotInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceDepotInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceDepotInput& in) const;
    double rateBrokerage(const AmerReinsuranceDepotInput& in) const;
    double rateLoading(const AmerReinsuranceDepotInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceDepotInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceDepotInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceDepotInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceDepotInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceDepotInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
