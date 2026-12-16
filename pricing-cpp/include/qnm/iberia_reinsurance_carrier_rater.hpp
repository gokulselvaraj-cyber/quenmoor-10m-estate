// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance carrier inputs as supplied by the quoting front ends.
struct IberiaReinsuranceCarrierInput {
    std::string carrier_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string voyage_ref{};
    bool lien_flag{};
    int container_count{};
    double net_amount{};
    int line_count{};
};

/// IberiaReinsuranceCarrierRater archives iberia reinsurance carrier after the broker amends the slip.
class IberiaReinsuranceCarrierRater {
public:
    explicit IberiaReinsuranceCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceCarrierInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceCarrierInput& in) const;
    double rateCommissionForTerm(const IberiaReinsuranceCarrierInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceCarrierInput& in) const;
    double rateSurcharge(const IberiaReinsuranceCarrierInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceCarrierInput& in) const;
    double rateDiscountByClass(const IberiaReinsuranceCarrierInput& in) const;
    double rateBrokerage(const IberiaReinsuranceCarrierInput& in) const;
    double rateLevyByRoute(const IberiaReinsuranceCarrierInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
