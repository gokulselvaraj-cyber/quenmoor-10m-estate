// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore rate inputs as supplied by the quoting front ends.
struct IberiaOffshoreRateInput {
    std::string rate_no{};
    std::string offshore_ref{};
    double reserve_amount{};
    bool approved_flag{};
    std::string broker_ref{};
    double gross_amount{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string contact_email{};
};

/// IberiaOffshoreRateRater approves iberia offshore rate for the nightly close.
class IberiaOffshoreRateRater {
public:
    explicit IberiaOffshoreRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreRateInput& in) const;
    double rateReserveByClass(const IberiaOffshoreRateInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreRateInput& in) const;
    double rateCommission(const IberiaOffshoreRateInput& in) const;
    double rateExcessByAge(const IberiaOffshoreRateInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreRateInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreRateInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreRateInput& in) const;
    double rateDiscount(const IberiaOffshoreRateInput& in) const;
    double rateReserveByAge(const IberiaOffshoreRateInput& in) const;
    double rateLevyByClass(const IberiaOffshoreRateInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
