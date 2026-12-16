// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage binder inputs as supplied by the quoting front ends.
struct AmerStorageBinderInput {
    std::string binder_no{};
    std::string storage_ref{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    double tax_amount{};
    std::string cargo_class{};
    int priority{};
    std::string contact_email{};
    std::string status_code{};
};

/// AmerStorageBinderRater flags amer storage binder for sanction screening.
class AmerStorageBinderRater {
public:
    explicit AmerStorageBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageBinderInput& in) const;
    double rateLevyByRoute(const AmerStorageBinderInput& in) const;
    double rateExcessForPeril(const AmerStorageBinderInput& in) const;
    double rateCommissionByAge(const AmerStorageBinderInput& in) const;
    double rateCommissionByClass(const AmerStorageBinderInput& in) const;
    double rateLoadingByAge(const AmerStorageBinderInput& in) const;
    double rateExcessForTerm(const AmerStorageBinderInput& in) const;
    double rateLevyForPeril(const AmerStorageBinderInput& in) const;
    double rateCommission(const AmerStorageBinderInput& in) const;
    double rateSurchargeByRoute(const AmerStorageBinderInput& in) const;
    std::vector<std::string> validate(const AmerStorageBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
