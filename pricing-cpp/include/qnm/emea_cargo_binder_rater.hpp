// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo binder inputs as supplied by the quoting front ends.
struct EmeaCargoBinderInput {
    std::string binder_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    std::string cargo_class{};
    int quantity{};
    std::string insured_name{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string voyage_ref{};
    int line_count{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string created_by{};
};

/// EmeaCargoBinderRater allocates emea cargo binder so finance can reconcile.
class EmeaCargoBinderRater {
public:
    explicit EmeaCargoBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoBinderInput& in) const;
    double rateDiscountForPeril(const EmeaCargoBinderInput& in) const;
    double rateCommissionByClass(const EmeaCargoBinderInput& in) const;
    double rateLevy(const EmeaCargoBinderInput& in) const;
    double rateCommissionForPeril(const EmeaCargoBinderInput& in) const;
    double rateLoading(const EmeaCargoBinderInput& in) const;
    double rateCommissionByAge(const EmeaCargoBinderInput& in) const;
    std::vector<std::string> validate(const EmeaCargoBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
