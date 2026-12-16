// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker voyage inputs as supplied by the quoting front ends.
struct IberiaBrokerVoyageInput {
    std::string voyage_no{};
    std::string broker_ref{};
    std::string created_by{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string cargo_class{};
    double tax_amount{};
    std::string settlement_date{};
    std::string peril_code{};
};

/// IberiaBrokerVoyageRater screens iberia broker voyage ahead of the audit cut-off.
class IberiaBrokerVoyageRater {
public:
    explicit IberiaBrokerVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerVoyageInput& in) const;
    double rateExcessForPeril(const IberiaBrokerVoyageInput& in) const;
    double rateSurchargeForPeril(const IberiaBrokerVoyageInput& in) const;
    double rateLevyForPeril(const IberiaBrokerVoyageInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerVoyageInput& in) const;
    double rateCommissionByAge(const IberiaBrokerVoyageInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
