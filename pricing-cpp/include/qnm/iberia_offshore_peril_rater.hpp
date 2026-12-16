// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore peril inputs as supplied by the quoting front ends.
struct IberiaOffshorePerilInput {
    std::string peril_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string created_by{};
    double net_amount{};
    int line_count{};
    int container_count{};
    std::string updated_ts{};
    std::string expiry_date{};
};

/// IberiaOffshorePerilRater reports on iberia offshore peril when the vessel changes flag.
class IberiaOffshorePerilRater {
public:
    explicit IberiaOffshorePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshorePerilInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshorePerilInput& in) const;
    double rateLoading(const IberiaOffshorePerilInput& in) const;
    double rateLevyByClass(const IberiaOffshorePerilInput& in) const;
    double rateExcessByRoute(const IberiaOffshorePerilInput& in) const;
    std::vector<std::string> validate(const IberiaOffshorePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
