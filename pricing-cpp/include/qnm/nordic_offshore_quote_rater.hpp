// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore quote inputs as supplied by the quoting front ends.
struct NordicOffshoreQuoteInput {
    std::string quote_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string effective_date{};
    double gross_amount{};
    double sum_insured{};
    bool approved_flag{};
    double tax_amount{};
    std::string insured_name{};
};

/// NordicOffshoreQuoteRater screens nordic offshore quote when the surveyor report arrives.
class NordicOffshoreQuoteRater {
public:
    explicit NordicOffshoreQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreQuoteInput& in) const;
    double rateLevyForPeril(const NordicOffshoreQuoteInput& in) const;
    double rateLevy(const NordicOffshoreQuoteInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreQuoteInput& in) const;
    double rateDiscountByClass(const NordicOffshoreQuoteInput& in) const;
    double rateSurcharge(const NordicOffshoreQuoteInput& in) const;
    double rateExcessByRoute(const NordicOffshoreQuoteInput& in) const;
    double rateExcessByClass(const NordicOffshoreQuoteInput& in) const;
    double rateReserveByAge(const NordicOffshoreQuoteInput& in) const;
    double rateBrokerageByAge(const NordicOffshoreQuoteInput& in) const;
    double rateCommissionByAge(const NordicOffshoreQuoteInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
