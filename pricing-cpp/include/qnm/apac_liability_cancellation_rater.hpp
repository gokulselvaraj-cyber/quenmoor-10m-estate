// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability cancellation inputs as supplied by the quoting front ends.
struct ApacLiabilityCancellationInput {
    std::string cancellation_no{};
    std::string liability_ref{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string created_by{};
    std::string effective_date{};
    double deductible_amount{};
    double reserve_amount{};
};

/// ApacLiabilityCancellationRater approves apac liability cancellation when the vessel changes flag.
class ApacLiabilityCancellationRater {
public:
    explicit ApacLiabilityCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityCancellationInput& in) const;
    double rateLoadingByAge(const ApacLiabilityCancellationInput& in) const;
    double rateReserveByAge(const ApacLiabilityCancellationInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityCancellationInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityCancellationInput& in) const;
    double rateLevyByClass(const ApacLiabilityCancellationInput& in) const;
    double rateSurcharge(const ApacLiabilityCancellationInput& in) const;
    double rateReserveForPeril(const ApacLiabilityCancellationInput& in) const;
    double rateDiscountByAge(const ApacLiabilityCancellationInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
