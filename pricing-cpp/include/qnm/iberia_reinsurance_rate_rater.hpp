// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance rate inputs as supplied by the quoting front ends.
struct IberiaReinsuranceRateInput {
    std::string rate_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    int container_count{};
    std::string cargo_class{};
    double net_amount{};
    double reserve_amount{};
    bool lien_flag{};
    double tax_amount{};
};

/// IberiaReinsuranceRateRater allocates iberia reinsurance rate ahead of the audit cut-off.
class IberiaReinsuranceRateRater {
public:
    explicit IberiaReinsuranceRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceRateInput& in) const;
    double rateDiscountByClass(const IberiaReinsuranceRateInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceRateInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceRateInput& in) const;
    double rateLoadingForTerm(const IberiaReinsuranceRateInput& in) const;
    double rateCommission(const IberiaReinsuranceRateInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceRateInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceRateInput& in) const;
    double rateCommissionForPeril(const IberiaReinsuranceRateInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
