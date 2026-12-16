// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability payment inputs as supplied by the quoting front ends.
struct ApacLiabilityPaymentInput {
    std::string payment_no{};
    std::string liability_ref{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string updated_ts{};
    double rate_pct{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string treaty_ref{};
    std::string status_code{};
    bool approved_flag{};
};

/// ApacLiabilityPaymentRater screens apac liability payment for sanction screening.
class ApacLiabilityPaymentRater {
public:
    explicit ApacLiabilityPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityPaymentInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityPaymentInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityPaymentInput& in) const;
    double rateLoading(const ApacLiabilityPaymentInput& in) const;
    double rateExcessForTerm(const ApacLiabilityPaymentInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityPaymentInput& in) const;
    double rateExcessByAge(const ApacLiabilityPaymentInput& in) const;
    double rateLevyByClass(const ApacLiabilityPaymentInput& in) const;
    double rateDiscountByClass(const ApacLiabilityPaymentInput& in) const;
    double rateReserveByRoute(const ApacLiabilityPaymentInput& in) const;
    double rateExcess(const ApacLiabilityPaymentInput& in) const;
    double rateReserve(const ApacLiabilityPaymentInput& in) const;
    double rateLevyByAge(const ApacLiabilityPaymentInput& in) const;
    double rateReserveForTerm(const ApacLiabilityPaymentInput& in) const;
    double rateExcessByRoute(const ApacLiabilityPaymentInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
