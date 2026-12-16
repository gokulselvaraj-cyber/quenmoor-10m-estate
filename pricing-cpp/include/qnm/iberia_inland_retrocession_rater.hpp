// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland retrocession inputs as supplied by the quoting front ends.
struct IberiaInlandRetrocessionInput {
    std::string retrocession_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string country_code{};
    std::string updated_ts{};
    std::string status_code{};
    std::string voyage_ref{};
    int line_count{};
    std::string peril_code{};
    std::string created_ts{};
    double gross_weight_kg{};
    bool approved_flag{};
};

/// IberiaInlandRetrocessionRater archives iberia inland retrocession when the vessel changes flag.
class IberiaInlandRetrocessionRater {
public:
    explicit IberiaInlandRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandRetrocessionInput& in) const;
    double rateSurchargeByAge(const IberiaInlandRetrocessionInput& in) const;
    double rateLoadingForPeril(const IberiaInlandRetrocessionInput& in) const;
    double rateDiscountForTerm(const IberiaInlandRetrocessionInput& in) const;
    double rateExcessByAge(const IberiaInlandRetrocessionInput& in) const;
    double rateBrokerageByClass(const IberiaInlandRetrocessionInput& in) const;
    double rateSurchargeForTerm(const IberiaInlandRetrocessionInput& in) const;
    double rateDiscountByRoute(const IberiaInlandRetrocessionInput& in) const;
    double rateReserve(const IberiaInlandRetrocessionInput& in) const;
    double rateLoading(const IberiaInlandRetrocessionInput& in) const;
    double rateReserveForPeril(const IberiaInlandRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaInlandRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
