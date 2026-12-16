// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo retrocession inputs as supplied by the quoting front ends.
struct AmerCargoRetrocessionInput {
    std::string retrocession_no{};
    std::string cargo_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string created_by{};
    double reserve_amount{};
    double net_amount{};
    bool lien_flag{};
};

/// AmerCargoRetrocessionRater reconciles amer cargo retrocession for the quarter-end accrual.
class AmerCargoRetrocessionRater {
public:
    explicit AmerCargoRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoRetrocessionInput& in) const;
    double rateReserveForPeril(const AmerCargoRetrocessionInput& in) const;
    double rateCommissionByAge(const AmerCargoRetrocessionInput& in) const;
    double rateExcess(const AmerCargoRetrocessionInput& in) const;
    double rateExcessForPeril(const AmerCargoRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerCargoRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
