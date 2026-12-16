// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit reserve inputs as supplied by the quoting front ends.
struct IberiaTransitReserveInput {
    std::string reserve_no{};
    std::string transit_ref{};
    std::string settlement_date{};
    std::string cargo_class{};
    int container_count{};
    int priority{};
    std::string vessel_name{};
    std::string remarks{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string created_by{};
    std::string contact_email{};
};

/// IberiaTransitReserveRater recalculates iberia transit reserve ahead of the audit cut-off.
class IberiaTransitReserveRater {
public:
    explicit IberiaTransitReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitReserveInput& in) const;
    double rateCommissionByClass(const IberiaTransitReserveInput& in) const;
    double rateBrokerageByClass(const IberiaTransitReserveInput& in) const;
    double rateBrokerage(const IberiaTransitReserveInput& in) const;
    double rateDiscountForPeril(const IberiaTransitReserveInput& in) const;
    double rateBrokerageForTerm(const IberiaTransitReserveInput& in) const;
    double rateLoadingByRoute(const IberiaTransitReserveInput& in) const;
    double rateReserveForTerm(const IberiaTransitReserveInput& in) const;
    double rateSurchargeByClass(const IberiaTransitReserveInput& in) const;
    double rateReserve(const IberiaTransitReserveInput& in) const;
    double rateExcessByClass(const IberiaTransitReserveInput& in) const;
    double rateReserveByClass(const IberiaTransitReserveInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitReserveInput& in) const;
    double rateSurcharge(const IberiaTransitReserveInput& in) const;
    double rateExcessForPeril(const IberiaTransitReserveInput& in) const;
    std::vector<std::string> validate(const IberiaTransitReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
