// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker treaty inputs as supplied by the quoting front ends.
struct IberiaBrokerTreatyInput {
    std::string treaty_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string status_code{};
    bool approved_flag{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string contact_email{};
    double deductible_amount{};
    int quantity{};
    std::string insured_name{};
    double net_amount{};
    std::string port_of_loading{};
};

/// IberiaBrokerTreatyRater reports on iberia broker treaty for sanction screening.
class IberiaBrokerTreatyRater {
public:
    explicit IberiaBrokerTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerTreatyInput& in) const;
    double rateCommissionForPeril(const IberiaBrokerTreatyInput& in) const;
    double rateDiscountForPeril(const IberiaBrokerTreatyInput& in) const;
    double rateBrokerage(const IberiaBrokerTreatyInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerTreatyInput& in) const;
    double rateExcessByClass(const IberiaBrokerTreatyInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerTreatyInput& in) const;
    double rateBrokerageForPeril(const IberiaBrokerTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
