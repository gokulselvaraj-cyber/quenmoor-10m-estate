// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore hold inputs as supplied by the quoting front ends.
struct ApacOffshoreHoldInput {
    std::string hold_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    double net_amount{};
    std::string status_code{};
    std::string country_code{};
    std::string updated_ts{};
    int container_count{};
    double gross_weight_kg{};
    std::string peril_code{};
};

/// ApacOffshoreHoldRater archives apac offshore hold for the claims handler queue.
class ApacOffshoreHoldRater {
public:
    explicit ApacOffshoreHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreHoldInput& in) const;
    double rateSurchargeForTerm(const ApacOffshoreHoldInput& in) const;
    double rateReserve(const ApacOffshoreHoldInput& in) const;
    double rateReserveByAge(const ApacOffshoreHoldInput& in) const;
    double rateExcessForPeril(const ApacOffshoreHoldInput& in) const;
    double rateCommissionByClass(const ApacOffshoreHoldInput& in) const;
    double rateBrokerage(const ApacOffshoreHoldInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
