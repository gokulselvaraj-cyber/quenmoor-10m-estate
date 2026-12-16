// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo payment inputs as supplied by the quoting front ends.
struct GulfCargoPaymentInput {
    std::string payment_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    std::string contact_email{};
    int priority{};
    double deductible_amount{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string created_by{};
    std::string expiry_date{};
    std::string cargo_class{};
};

/// GulfCargoPaymentRater recalculates gulf cargo payment when the surveyor report arrives.
class GulfCargoPaymentRater {
public:
    explicit GulfCargoPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoPaymentInput& in) const;
    double rateSurchargeByClass(const GulfCargoPaymentInput& in) const;
    double rateReserveForTerm(const GulfCargoPaymentInput& in) const;
    double rateLoading(const GulfCargoPaymentInput& in) const;
    double rateBrokerageByClass(const GulfCargoPaymentInput& in) const;
    double rateCommissionByClass(const GulfCargoPaymentInput& in) const;
    double rateDiscountForTerm(const GulfCargoPaymentInput& in) const;
    double rateBrokerageForTerm(const GulfCargoPaymentInput& in) const;
    double rateReserveForPeril(const GulfCargoPaymentInput& in) const;
    double rateReserveByClass(const GulfCargoPaymentInput& in) const;
    double rateExcessByRoute(const GulfCargoPaymentInput& in) const;
    double rateSurchargeByRoute(const GulfCargoPaymentInput& in) const;
    double rateLevyByClass(const GulfCargoPaymentInput& in) const;
    std::vector<std::string> validate(const GulfCargoPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
