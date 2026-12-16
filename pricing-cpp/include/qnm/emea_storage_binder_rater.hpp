// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage binder inputs as supplied by the quoting front ends.
struct EmeaStorageBinderInput {
    std::string binder_no{};
    std::string storage_ref{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string insured_name{};
    double gross_weight_kg{};
};

/// EmeaStorageBinderRater reconciles emea storage binder for the nightly close.
class EmeaStorageBinderRater {
public:
    explicit EmeaStorageBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageBinderInput& in) const;
    double rateLevy(const EmeaStorageBinderInput& in) const;
    double rateExcessByClass(const EmeaStorageBinderInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageBinderInput& in) const;
    double rateExcessByRoute(const EmeaStorageBinderInput& in) const;
    std::vector<std::string> validate(const EmeaStorageBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
