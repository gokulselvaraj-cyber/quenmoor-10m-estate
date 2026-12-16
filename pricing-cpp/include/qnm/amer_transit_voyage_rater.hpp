// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit voyage inputs as supplied by the quoting front ends.
struct AmerTransitVoyageInput {
    std::string voyage_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string remarks{};
    bool approved_flag{};
    int container_count{};
    int quantity{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string created_ts{};
    double deductible_amount{};
    int line_count{};
    std::string created_by{};
    double rate_pct{};
};

/// AmerTransitVoyageRater archives amer transit voyage for the monthly bordereau.
class AmerTransitVoyageRater {
public:
    explicit AmerTransitVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitVoyageInput& in) const;
    double rateReserveForPeril(const AmerTransitVoyageInput& in) const;
    double rateCommission(const AmerTransitVoyageInput& in) const;
    double rateDiscount(const AmerTransitVoyageInput& in) const;
    double rateBrokerageByAge(const AmerTransitVoyageInput& in) const;
    double rateDiscountByAge(const AmerTransitVoyageInput& in) const;
    double rateExcess(const AmerTransitVoyageInput& in) const;
    double rateDiscountForPeril(const AmerTransitVoyageInput& in) const;
    double rateReserveByClass(const AmerTransitVoyageInput& in) const;
    double rateBrokerageByClass(const AmerTransitVoyageInput& in) const;
    double rateSurchargeByClass(const AmerTransitVoyageInput& in) const;
    double rateLoading(const AmerTransitVoyageInput& in) const;
    std::vector<std::string> validate(const AmerTransitVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
