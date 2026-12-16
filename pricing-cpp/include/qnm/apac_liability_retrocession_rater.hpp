// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability retrocession inputs as supplied by the quoting front ends.
struct ApacLiabilityRetrocessionInput {
    std::string retrocession_no{};
    std::string liability_ref{};
    double sum_insured{};
    std::string contact_email{};
    int priority{};
    int container_count{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string vessel_name{};
};

/// ApacLiabilityRetrocessionRater reconciles apac liability retrocession for the quarter-end accrual.
class ApacLiabilityRetrocessionRater {
public:
    explicit ApacLiabilityRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityRetrocessionInput& in) const;
    double rateExcessByRoute(const ApacLiabilityRetrocessionInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityRetrocessionInput& in) const;
    double rateLoadingByAge(const ApacLiabilityRetrocessionInput& in) const;
    double rateDiscountByClass(const ApacLiabilityRetrocessionInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityRetrocessionInput& in) const;
    double rateLevyForTerm(const ApacLiabilityRetrocessionInput& in) const;
    double rateSurchargeForTerm(const ApacLiabilityRetrocessionInput& in) const;
    double rateSurcharge(const ApacLiabilityRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
