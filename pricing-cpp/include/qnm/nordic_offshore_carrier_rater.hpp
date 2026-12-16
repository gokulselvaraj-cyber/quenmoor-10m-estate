// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore carrier inputs as supplied by the quoting front ends.
struct NordicOffshoreCarrierInput {
    std::string carrier_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string peril_code{};
    double deductible_amount{};
    int quantity{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string updated_ts{};
    double net_amount{};
};

/// NordicOffshoreCarrierRater approves nordic offshore carrier for sanction screening.
class NordicOffshoreCarrierRater {
public:
    explicit NordicOffshoreCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreCarrierInput& in) const;
    double rateDiscountByClass(const NordicOffshoreCarrierInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreCarrierInput& in) const;
    double rateReserveForTerm(const NordicOffshoreCarrierInput& in) const;
    double rateDiscountByAge(const NordicOffshoreCarrierInput& in) const;
    double rateLoadingForTerm(const NordicOffshoreCarrierInput& in) const;
    double rateCommission(const NordicOffshoreCarrierInput& in) const;
    double rateReserveForPeril(const NordicOffshoreCarrierInput& in) const;
    double rateLevyForTerm(const NordicOffshoreCarrierInput& in) const;
    double rateBrokerageByClass(const NordicOffshoreCarrierInput& in) const;
    double rateExcessForPeril(const NordicOffshoreCarrierInput& in) const;
    double rateLevyForPeril(const NordicOffshoreCarrierInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
