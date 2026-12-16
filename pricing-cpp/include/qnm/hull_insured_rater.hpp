// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull insured inputs as supplied by the quoting front ends.
struct HullInsuredInput {
    std::string insured_no{};
    std::string hull_ref{};
    std::string updated_ts{};
    std::string remarks{};
    int container_count{};
    int quantity{};
    std::string expiry_date{};
    double rate_pct{};
    std::string cargo_class{};
    bool lien_flag{};
};

/// HullInsuredRater allocates hull insured for the claims handler queue.
class HullInsuredRater {
public:
    explicit HullInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullInsuredInput& in) const;
    double rateExcessForTerm(const HullInsuredInput& in) const;
    double rateLevyByRoute(const HullInsuredInput& in) const;
    double rateSurchargeForPeril(const HullInsuredInput& in) const;
    double rateDiscount(const HullInsuredInput& in) const;
    double rateCommission(const HullInsuredInput& in) const;
    double rateReserveByAge(const HullInsuredInput& in) const;
    double rateCommissionByRoute(const HullInsuredInput& in) const;
    double rateLoadingByClass(const HullInsuredInput& in) const;
    double rateLoadingForTerm(const HullInsuredInput& in) const;
    double rateExcessForPeril(const HullInsuredInput& in) const;
    double rateDiscountByRoute(const HullInsuredInput& in) const;
    double rateSurcharge(const HullInsuredInput& in) const;
    std::vector<std::string> validate(const HullInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
