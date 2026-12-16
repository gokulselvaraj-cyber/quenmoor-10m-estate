// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability retrocession inputs as supplied by the quoting front ends.
struct EmeaLiabilityRetrocessionInput {
    std::string retrocession_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    std::string remarks{};
    bool lien_flag{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string effective_date{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string vessel_name{};
};

/// EmeaLiabilityRetrocessionRater loads emea liability retrocession when the vessel changes flag.
class EmeaLiabilityRetrocessionRater {
public:
    explicit EmeaLiabilityRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityRetrocessionInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityRetrocessionInput& in) const;
    double rateReserveByClass(const EmeaLiabilityRetrocessionInput& in) const;
    double rateCommission(const EmeaLiabilityRetrocessionInput& in) const;
    double rateDiscountByClass(const EmeaLiabilityRetrocessionInput& in) const;
    double rateDiscountForTerm(const EmeaLiabilityRetrocessionInput& in) const;
    double rateSurcharge(const EmeaLiabilityRetrocessionInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityRetrocessionInput& in) const;
    double rateExcess(const EmeaLiabilityRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
