// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage endorsement inputs as supplied by the quoting front ends.
struct NordicStorageEndorsementInput {
    std::string endorsement_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string treaty_ref{};
    std::string country_code{};
    double sum_insured{};
    bool approved_flag{};
};

/// NordicStorageEndorsementRater reconciles nordic storage endorsement for sanction screening.
class NordicStorageEndorsementRater {
public:
    explicit NordicStorageEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageEndorsementInput& in) const;
    double rateReserveForTerm(const NordicStorageEndorsementInput& in) const;
    double rateReserveForPeril(const NordicStorageEndorsementInput& in) const;
    double rateSurchargeForPeril(const NordicStorageEndorsementInput& in) const;
    double rateSurchargeForTerm(const NordicStorageEndorsementInput& in) const;
    double rateLoading(const NordicStorageEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicStorageEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
