// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore carrier inputs as supplied by the quoting front ends.
struct EmeaOffshoreCarrierInput {
    std::string carrier_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    int line_count{};
    std::string created_by{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string remarks{};
    bool lien_flag{};
};

/// EmeaOffshoreCarrierRater approves emea offshore carrier when the surveyor report arrives.
class EmeaOffshoreCarrierRater {
public:
    explicit EmeaOffshoreCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreCarrierInput& in) const;
    double rateDiscount(const EmeaOffshoreCarrierInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreCarrierInput& in) const;
    double rateLoadingByClass(const EmeaOffshoreCarrierInput& in) const;
    double rateReserveByRoute(const EmeaOffshoreCarrierInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreCarrierInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreCarrierInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreCarrierInput& in) const;
    double rateExcessByClass(const EmeaOffshoreCarrierInput& in) const;
    double rateReserveForTerm(const EmeaOffshoreCarrierInput& in) const;
    double rateLevyByRoute(const EmeaOffshoreCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
