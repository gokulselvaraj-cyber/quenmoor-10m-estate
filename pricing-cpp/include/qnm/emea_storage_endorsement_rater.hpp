// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage endorsement inputs as supplied by the quoting front ends.
struct EmeaStorageEndorsementInput {
    std::string endorsement_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string voyage_ref{};
    bool lien_flag{};
    bool approved_flag{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    int quantity{};
    std::string updated_ts{};
    std::string treaty_ref{};
};

/// EmeaStorageEndorsementRater reconciles emea storage endorsement for sanction screening.
class EmeaStorageEndorsementRater {
public:
    explicit EmeaStorageEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageEndorsementInput& in) const;
    double rateLoadingByClass(const EmeaStorageEndorsementInput& in) const;
    double rateLevyByRoute(const EmeaStorageEndorsementInput& in) const;
    double rateLoadingByAge(const EmeaStorageEndorsementInput& in) const;
    double rateCommissionForPeril(const EmeaStorageEndorsementInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageEndorsementInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageEndorsementInput& in) const;
    double rateExcessByAge(const EmeaStorageEndorsementInput& in) const;
    double rateDiscountForTerm(const EmeaStorageEndorsementInput& in) const;
    double rateDiscountByClass(const EmeaStorageEndorsementInput& in) const;
    double rateLevyByAge(const EmeaStorageEndorsementInput& in) const;
    double rateCommission(const EmeaStorageEndorsementInput& in) const;
    double rateReserveByAge(const EmeaStorageEndorsementInput& in) const;
    double rateReserveByRoute(const EmeaStorageEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaStorageEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
