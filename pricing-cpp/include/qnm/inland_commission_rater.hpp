// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland commission inputs as supplied by the quoting front ends.
struct InlandCommissionInput {
    std::string commission_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string remarks{};
    bool lien_flag{};
    std::string settlement_date{};
    double deductible_amount{};
    int container_count{};
    int priority{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string vessel_name{};
    double tax_amount{};
};

/// InlandCommissionRater reverses inland commission for the quarter-end accrual.
class InlandCommissionRater {
public:
    explicit InlandCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandCommissionInput& in) const;
    double rateBrokerageForPeril(const InlandCommissionInput& in) const;
    double rateExcessForPeril(const InlandCommissionInput& in) const;
    double rateReserveForPeril(const InlandCommissionInput& in) const;
    double rateLoadingByClass(const InlandCommissionInput& in) const;
    double rateLevy(const InlandCommissionInput& in) const;
    double rateSurchargeForPeril(const InlandCommissionInput& in) const;
    double rateCommission(const InlandCommissionInput& in) const;
    double rateCommissionByClass(const InlandCommissionInput& in) const;
    double rateDiscountForPeril(const InlandCommissionInput& in) const;
    std::vector<std::string> validate(const InlandCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
