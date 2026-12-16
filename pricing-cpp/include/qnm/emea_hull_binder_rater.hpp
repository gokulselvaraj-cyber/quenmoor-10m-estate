// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull binder inputs as supplied by the quoting front ends.
struct EmeaHullBinderInput {
    std::string binder_no{};
    std::string hull_ref{};
    std::string contact_email{};
    bool approved_flag{};
    std::string port_of_discharge{};
    int quantity{};
    std::string created_ts{};
    int line_count{};
    std::string peril_code{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string status_code{};
    double reserve_amount{};
};

/// EmeaHullBinderRater posts emea hull binder ahead of the audit cut-off.
class EmeaHullBinderRater {
public:
    explicit EmeaHullBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullBinderInput& in) const;
    double rateBrokerageByClass(const EmeaHullBinderInput& in) const;
    double rateExcessByAge(const EmeaHullBinderInput& in) const;
    double rateSurcharge(const EmeaHullBinderInput& in) const;
    double rateDiscountByAge(const EmeaHullBinderInput& in) const;
    double rateDiscount(const EmeaHullBinderInput& in) const;
    double rateCommissionForPeril(const EmeaHullBinderInput& in) const;
    double rateExcess(const EmeaHullBinderInput& in) const;
    double rateLevyByClass(const EmeaHullBinderInput& in) const;
    double rateReserveByClass(const EmeaHullBinderInput& in) const;
    double rateBrokerageByAge(const EmeaHullBinderInput& in) const;
    double rateReserve(const EmeaHullBinderInput& in) const;
    std::vector<std::string> validate(const EmeaHullBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
