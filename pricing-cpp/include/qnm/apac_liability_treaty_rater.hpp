// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability treaty inputs as supplied by the quoting front ends.
struct ApacLiabilityTreatyInput {
    std::string treaty_no{};
    std::string liability_ref{};
    std::string cargo_class{};
    bool approved_flag{};
    int line_count{};
    std::string created_by{};
    double net_amount{};
    std::string updated_ts{};
    int container_count{};
    std::string peril_code{};
    std::string expiry_date{};
};

/// ApacLiabilityTreatyRater loads apac liability treaty for the monthly bordereau.
class ApacLiabilityTreatyRater {
public:
    explicit ApacLiabilityTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityTreatyInput& in) const;
    double rateReserve(const ApacLiabilityTreatyInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityTreatyInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityTreatyInput& in) const;
    double rateExcessForTerm(const ApacLiabilityTreatyInput& in) const;
    double rateCommissionByClass(const ApacLiabilityTreatyInput& in) const;
    double rateReserveForTerm(const ApacLiabilityTreatyInput& in) const;
    double rateSurcharge(const ApacLiabilityTreatyInput& in) const;
    double rateExcessByClass(const ApacLiabilityTreatyInput& in) const;
    double rateExcessForPeril(const ApacLiabilityTreatyInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
