// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage endorsement inputs as supplied by the quoting front ends.
struct ApacStorageEndorsementInput {
    std::string endorsement_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    double net_amount{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string status_code{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string currency_code{};
};

/// ApacStorageEndorsementRater reconciles apac storage endorsement for the claims handler queue.
class ApacStorageEndorsementRater {
public:
    explicit ApacStorageEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageEndorsementInput& in) const;
    double rateDiscountForTerm(const ApacStorageEndorsementInput& in) const;
    double rateLoadingForTerm(const ApacStorageEndorsementInput& in) const;
    double rateReserveByClass(const ApacStorageEndorsementInput& in) const;
    double rateLevyByRoute(const ApacStorageEndorsementInput& in) const;
    double rateDiscountForPeril(const ApacStorageEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacStorageEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
