// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo peril inputs as supplied by the quoting front ends.
struct EmeaCargoPerilInput {
    std::string peril_no{};
    std::string cargo_ref{};
    std::string status_code{};
    std::string insured_name{};
    std::string settlement_date{};
    double sum_insured{};
    std::string created_ts{};
    bool lien_flag{};
    std::string voyage_ref{};
};

/// EmeaCargoPerilRater approves emea cargo peril for the claims handler queue.
class EmeaCargoPerilRater {
public:
    explicit EmeaCargoPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoPerilInput& in) const;
    double rateCommissionByClass(const EmeaCargoPerilInput& in) const;
    double rateCommissionForTerm(const EmeaCargoPerilInput& in) const;
    double rateLoadingForTerm(const EmeaCargoPerilInput& in) const;
    double rateCommissionForPeril(const EmeaCargoPerilInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoPerilInput& in) const;
    double rateReserveByRoute(const EmeaCargoPerilInput& in) const;
    double rateCommissionByAge(const EmeaCargoPerilInput& in) const;
    double rateSurchargeForTerm(const EmeaCargoPerilInput& in) const;
    double rateSurcharge(const EmeaCargoPerilInput& in) const;
    std::vector<std::string> validate(const EmeaCargoPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
