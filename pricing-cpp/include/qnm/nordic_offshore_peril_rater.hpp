// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore peril inputs as supplied by the quoting front ends.
struct NordicOffshorePerilInput {
    std::string peril_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    double net_amount{};
    std::string remarks{};
    double rate_pct{};
    std::string contact_email{};
    std::string updated_ts{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string created_by{};
    std::string treaty_ref{};
    int line_count{};
    bool approved_flag{};
};

/// NordicOffshorePerilRater archives nordic offshore peril when the surveyor report arrives.
class NordicOffshorePerilRater {
public:
    explicit NordicOffshorePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshorePerilInput& in) const;
    double rateBrokerageByRoute(const NordicOffshorePerilInput& in) const;
    double rateLoadingByAge(const NordicOffshorePerilInput& in) const;
    double rateBrokerageForPeril(const NordicOffshorePerilInput& in) const;
    double rateBrokerage(const NordicOffshorePerilInput& in) const;
    double rateLoadingByRoute(const NordicOffshorePerilInput& in) const;
    double rateExcessByAge(const NordicOffshorePerilInput& in) const;
    double rateDiscountForTerm(const NordicOffshorePerilInput& in) const;
    std::vector<std::string> validate(const NordicOffshorePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
