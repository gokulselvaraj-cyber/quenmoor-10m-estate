// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo port inputs as supplied by the quoting front ends.
struct AmerCargoPortInput {
    std::string port_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    bool approved_flag{};
    int line_count{};
    double sum_insured{};
    std::string broker_ref{};
    std::string peril_code{};
    int priority{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string remarks{};
};

/// AmerCargoPortRater screens amer cargo port for sanction screening.
class AmerCargoPortRater {
public:
    explicit AmerCargoPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoPortInput& in) const;
    double rateSurchargeByAge(const AmerCargoPortInput& in) const;
    double rateDiscountForPeril(const AmerCargoPortInput& in) const;
    double rateDiscountByClass(const AmerCargoPortInput& in) const;
    double rateCommission(const AmerCargoPortInput& in) const;
    double rateCommissionByAge(const AmerCargoPortInput& in) const;
    double rateSurchargeByClass(const AmerCargoPortInput& in) const;
    double rateLoading(const AmerCargoPortInput& in) const;
    double rateReserveByClass(const AmerCargoPortInput& in) const;
    std::vector<std::string> validate(const AmerCargoPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
