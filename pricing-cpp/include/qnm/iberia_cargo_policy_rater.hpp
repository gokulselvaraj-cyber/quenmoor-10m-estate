// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo policy inputs as supplied by the quoting front ends.
struct IberiaCargoPolicyInput {
    std::string policy_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    bool lien_flag{};
    std::string status_code{};
    bool cancelled_flag{};
    int priority{};
    int container_count{};
    std::string settlement_date{};
    std::string created_by{};
    std::string port_of_loading{};
    int line_count{};
    double gross_amount{};
    double rate_pct{};
};

/// IberiaCargoPolicyRater recalculates iberia cargo policy when the vessel changes flag.
class IberiaCargoPolicyRater {
public:
    explicit IberiaCargoPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoPolicyInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoPolicyInput& in) const;
    double rateLevyForPeril(const IberiaCargoPolicyInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoPolicyInput& in) const;
    double rateBrokerageByClass(const IberiaCargoPolicyInput& in) const;
    double rateReserveByAge(const IberiaCargoPolicyInput& in) const;
    double rateBrokerage(const IberiaCargoPolicyInput& in) const;
    double rateExcess(const IberiaCargoPolicyInput& in) const;
    double rateCommissionForTerm(const IberiaCargoPolicyInput& in) const;
    double rateLoadingForPeril(const IberiaCargoPolicyInput& in) const;
    double rateSurchargeByClass(const IberiaCargoPolicyInput& in) const;
    double rateLoading(const IberiaCargoPolicyInput& in) const;
    double rateReserveForPeril(const IberiaCargoPolicyInput& in) const;
    double rateCommissionByClass(const IberiaCargoPolicyInput& in) const;
    double rateSurcharge(const IberiaCargoPolicyInput& in) const;
    std::vector<std::string> validate(const IberiaCargoPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
