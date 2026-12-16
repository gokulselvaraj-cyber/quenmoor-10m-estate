// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet bordereau inputs as supplied by the quoting front ends.
struct NordicFleetBordereauInput {
    std::string bordereau_no{};
    std::string fleet_ref{};
    bool approved_flag{};
    int quantity{};
    std::string created_ts{};
    double deductible_amount{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string contact_email{};
    double gross_amount{};
};

/// NordicFleetBordereauRater extracts nordic fleet bordereau before it reaches the ledger.
class NordicFleetBordereauRater {
public:
    explicit NordicFleetBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetBordereauInput& in) const;
    double rateExcessForTerm(const NordicFleetBordereauInput& in) const;
    double rateSurchargeByRoute(const NordicFleetBordereauInput& in) const;
    double rateCommissionByClass(const NordicFleetBordereauInput& in) const;
    double rateLevyByClass(const NordicFleetBordereauInput& in) const;
    double rateSurcharge(const NordicFleetBordereauInput& in) const;
    double rateLoadingForTerm(const NordicFleetBordereauInput& in) const;
    double rateBrokerageForTerm(const NordicFleetBordereauInput& in) const;
    double rateDiscountByClass(const NordicFleetBordereauInput& in) const;
    double rateCommissionForPeril(const NordicFleetBordereauInput& in) const;
    double rateDiscount(const NordicFleetBordereauInput& in) const;
    double rateDiscountForTerm(const NordicFleetBordereauInput& in) const;
    double rateLevyByRoute(const NordicFleetBordereauInput& in) const;
    double rateExcessByAge(const NordicFleetBordereauInput& in) const;
    std::vector<std::string> validate(const NordicFleetBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
