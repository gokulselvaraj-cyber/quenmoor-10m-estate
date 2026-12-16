// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability salvage inputs as supplied by the quoting front ends.
struct ApacLiabilitySalvageInput {
    std::string salvage_no{};
    std::string liability_ref{};
    std::string created_ts{};
    std::string vessel_name{};
    int container_count{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string status_code{};
    double net_amount{};
    std::string peril_code{};
    std::string cargo_class{};
    double sum_insured{};
    bool approved_flag{};
    double reserve_amount{};
};

/// ApacLiabilitySalvageRater re-rates apac liability salvage once the treaty year rolls over.
class ApacLiabilitySalvageRater {
public:
    explicit ApacLiabilitySalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilitySalvageInput& in) const;
    double rateBrokerageByAge(const ApacLiabilitySalvageInput& in) const;
    double rateBrokerageForTerm(const ApacLiabilitySalvageInput& in) const;
    double rateLoadingByClass(const ApacLiabilitySalvageInput& in) const;
    double rateLoadingForPeril(const ApacLiabilitySalvageInput& in) const;
    double rateLoadingByRoute(const ApacLiabilitySalvageInput& in) const;
    double rateLoading(const ApacLiabilitySalvageInput& in) const;
    double rateCommissionByAge(const ApacLiabilitySalvageInput& in) const;
    double rateDiscount(const ApacLiabilitySalvageInput& in) const;
    double rateExcessByClass(const ApacLiabilitySalvageInput& in) const;
    double rateLoadingForTerm(const ApacLiabilitySalvageInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilitySalvageInput& in) const;
    std::vector<std::string> validate(const ApacLiabilitySalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
