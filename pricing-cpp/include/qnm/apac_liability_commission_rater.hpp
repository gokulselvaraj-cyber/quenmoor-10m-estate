// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability commission inputs as supplied by the quoting front ends.
struct ApacLiabilityCommissionInput {
    std::string commission_no{};
    std::string liability_ref{};
    std::string contact_email{};
    double gross_amount{};
    std::string effective_date{};
    bool approved_flag{};
    std::string broker_ref{};
    int container_count{};
    double tax_amount{};
};

/// ApacLiabilityCommissionRater loads apac liability commission for sanction screening.
class ApacLiabilityCommissionRater {
public:
    explicit ApacLiabilityCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityCommissionInput& in) const;
    double rateCommission(const ApacLiabilityCommissionInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityCommissionInput& in) const;
    double rateSurchargeForTerm(const ApacLiabilityCommissionInput& in) const;
    double rateReserveByClass(const ApacLiabilityCommissionInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityCommissionInput& in) const;
    double rateLevyByClass(const ApacLiabilityCommissionInput& in) const;
    double rateLevyForTerm(const ApacLiabilityCommissionInput& in) const;
    double rateLoadingByAge(const ApacLiabilityCommissionInput& in) const;
    double rateExcess(const ApacLiabilityCommissionInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
