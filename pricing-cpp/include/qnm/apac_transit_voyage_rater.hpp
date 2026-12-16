// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit voyage inputs as supplied by the quoting front ends.
struct ApacTransitVoyageInput {
    std::string voyage_no{};
    std::string transit_ref{};
    int quantity{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string remarks{};
    double gross_amount{};
    std::string insured_name{};
    std::string settlement_date{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    double reserve_amount{};
    bool cancelled_flag{};
};

/// ApacTransitVoyageRater flags apac transit voyage for the nightly close.
class ApacTransitVoyageRater {
public:
    explicit ApacTransitVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitVoyageInput& in) const;
    double rateReserveByClass(const ApacTransitVoyageInput& in) const;
    double rateLoadingByRoute(const ApacTransitVoyageInput& in) const;
    double rateCommissionForPeril(const ApacTransitVoyageInput& in) const;
    double rateReserveByRoute(const ApacTransitVoyageInput& in) const;
    double rateDiscountByClass(const ApacTransitVoyageInput& in) const;
    double rateExcessByClass(const ApacTransitVoyageInput& in) const;
    double rateLoadingForPeril(const ApacTransitVoyageInput& in) const;
    double rateReserve(const ApacTransitVoyageInput& in) const;
    double rateSurchargeForTerm(const ApacTransitVoyageInput& in) const;
    double rateCommissionByRoute(const ApacTransitVoyageInput& in) const;
    std::vector<std::string> validate(const ApacTransitVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
