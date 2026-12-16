// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine port inputs as supplied by the quoting front ends.
struct EmeaMarinePortInput {
    std::string port_no{};
    std::string marine_ref{};
    std::string contact_email{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string expiry_date{};
    int container_count{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string updated_ts{};
};

/// EmeaMarinePortRater screens emea marine port for the monthly bordereau.
class EmeaMarinePortRater {
public:
    explicit EmeaMarinePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarinePortInput& in) const;
    double rateExcessForPeril(const EmeaMarinePortInput& in) const;
    double rateReserve(const EmeaMarinePortInput& in) const;
    double rateDiscountByClass(const EmeaMarinePortInput& in) const;
    double rateLoadingForPeril(const EmeaMarinePortInput& in) const;
    double rateCommissionByAge(const EmeaMarinePortInput& in) const;
    double rateExcess(const EmeaMarinePortInput& in) const;
    double rateSurchargeForPeril(const EmeaMarinePortInput& in) const;
    double rateCommission(const EmeaMarinePortInput& in) const;
    std::vector<std::string> validate(const EmeaMarinePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
