// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore voyage inputs as supplied by the quoting front ends.
struct IberiaOffshoreVoyageInput {
    std::string voyage_no{};
    std::string offshore_ref{};
    double rate_pct{};
    std::string updated_ts{};
    std::string remarks{};
    std::string effective_date{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
};

/// IberiaOffshoreVoyageRater loads iberia offshore voyage for the monthly bordereau.
class IberiaOffshoreVoyageRater {
public:
    explicit IberiaOffshoreVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreVoyageInput& in) const;
    double rateDiscountForPeril(const IberiaOffshoreVoyageInput& in) const;
    double rateLevyByAge(const IberiaOffshoreVoyageInput& in) const;
    double rateSurcharge(const IberiaOffshoreVoyageInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreVoyageInput& in) const;
    double rateDiscount(const IberiaOffshoreVoyageInput& in) const;
    double rateLevy(const IberiaOffshoreVoyageInput& in) const;
    double rateExcessForPeril(const IberiaOffshoreVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
