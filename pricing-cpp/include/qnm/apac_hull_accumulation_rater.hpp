// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull accumulation inputs as supplied by the quoting front ends.
struct ApacHullAccumulationInput {
    std::string accumulation_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string created_ts{};
    int container_count{};
    double reserve_amount{};
    std::string status_code{};
    double gross_amount{};
    double deductible_amount{};
    bool approved_flag{};
};

/// ApacHullAccumulationRater screens apac hull accumulation when the vessel changes flag.
class ApacHullAccumulationRater {
public:
    explicit ApacHullAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullAccumulationInput& in) const;
    double rateDiscountForTerm(const ApacHullAccumulationInput& in) const;
    double rateBrokerageByAge(const ApacHullAccumulationInput& in) const;
    double rateCommissionForPeril(const ApacHullAccumulationInput& in) const;
    double rateLevyForTerm(const ApacHullAccumulationInput& in) const;
    double rateSurchargeByAge(const ApacHullAccumulationInput& in) const;
    double rateLoadingByAge(const ApacHullAccumulationInput& in) const;
    double rateSurchargeByClass(const ApacHullAccumulationInput& in) const;
    double rateSurchargeByRoute(const ApacHullAccumulationInput& in) const;
    double rateCommission(const ApacHullAccumulationInput& in) const;
    double rateLoading(const ApacHullAccumulationInput& in) const;
    double rateBrokerageByRoute(const ApacHullAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacHullAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
