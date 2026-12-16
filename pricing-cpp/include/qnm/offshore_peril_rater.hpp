// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore peril inputs as supplied by the quoting front ends.
struct OffshorePerilInput {
    std::string peril_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    int container_count{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    double sum_insured{};
    double net_amount{};
    bool cancelled_flag{};
    double reserve_amount{};
    bool approved_flag{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string settlement_date{};
};

/// OffshorePerilRater allocates offshore peril for the monthly bordereau.
class OffshorePerilRater {
public:
    explicit OffshorePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshorePerilInput& in) const;
    double rateCommissionByAge(const OffshorePerilInput& in) const;
    double rateReserveByRoute(const OffshorePerilInput& in) const;
    double rateExcess(const OffshorePerilInput& in) const;
    double rateLevy(const OffshorePerilInput& in) const;
    double rateExcessForTerm(const OffshorePerilInput& in) const;
    double rateCommissionForTerm(const OffshorePerilInput& in) const;
    double rateLevyByClass(const OffshorePerilInput& in) const;
    double rateLoading(const OffshorePerilInput& in) const;
    double rateDiscountForTerm(const OffshorePerilInput& in) const;
    double rateSurchargeByRoute(const OffshorePerilInput& in) const;
    double rateReserve(const OffshorePerilInput& in) const;
    std::vector<std::string> validate(const OffshorePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
