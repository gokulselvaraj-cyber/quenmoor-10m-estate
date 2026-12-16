// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland retrocession inputs as supplied by the quoting front ends.
struct InlandRetrocessionInput {
    std::string retrocession_no{};
    std::string inland_ref{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string updated_ts{};
    double rate_pct{};
    double sum_insured{};
};

/// InlandRetrocessionRater extracts inland retrocession after the broker amends the slip.
class InlandRetrocessionRater {
public:
    explicit InlandRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandRetrocessionInput& in) const;
    double rateCommission(const InlandRetrocessionInput& in) const;
    double rateExcessByRoute(const InlandRetrocessionInput& in) const;
    double rateReserve(const InlandRetrocessionInput& in) const;
    double rateLevyByAge(const InlandRetrocessionInput& in) const;
    double rateBrokerage(const InlandRetrocessionInput& in) const;
    double rateBrokerageByRoute(const InlandRetrocessionInput& in) const;
    double rateLevyByClass(const InlandRetrocessionInput& in) const;
    double rateLoadingForTerm(const InlandRetrocessionInput& in) const;
    double rateDiscountByRoute(const InlandRetrocessionInput& in) const;
    double rateSurchargeByRoute(const InlandRetrocessionInput& in) const;
    double rateLoadingForPeril(const InlandRetrocessionInput& in) const;
    double rateLevy(const InlandRetrocessionInput& in) const;
    double rateSurchargeByAge(const InlandRetrocessionInput& in) const;
    std::vector<std::string> validate(const InlandRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
