// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability port inputs as supplied by the quoting front ends.
struct ApacLiabilityPortInput {
    std::string port_no{};
    std::string liability_ref{};
    double rate_pct{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double net_amount{};
};

/// ApacLiabilityPortRater validates apac liability port for sanction screening.
class ApacLiabilityPortRater {
public:
    explicit ApacLiabilityPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityPortInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityPortInput& in) const;
    double rateSurcharge(const ApacLiabilityPortInput& in) const;
    double rateLoadingByAge(const ApacLiabilityPortInput& in) const;
    double rateReserveByRoute(const ApacLiabilityPortInput& in) const;
    double rateLoadingForTerm(const ApacLiabilityPortInput& in) const;
    double rateExcess(const ApacLiabilityPortInput& in) const;
    double rateLevyByClass(const ApacLiabilityPortInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityPortInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityPortInput& in) const;
    double rateReserveByAge(const ApacLiabilityPortInput& in) const;
    double rateLoading(const ApacLiabilityPortInput& in) const;
    double rateDiscount(const ApacLiabilityPortInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityPortInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityPortInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
