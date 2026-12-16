// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability port inputs as supplied by the quoting front ends.
struct EmeaLiabilityPortInput {
    std::string port_no{};
    std::string liability_ref{};
    double deductible_amount{};
    std::string contact_email{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string created_by{};
    int priority{};
    bool approved_flag{};
    std::string status_code{};
};

/// EmeaLiabilityPortRater flags emea liability port ahead of the audit cut-off.
class EmeaLiabilityPortRater {
public:
    explicit EmeaLiabilityPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityPortInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityPortInput& in) const;
    double rateDiscountForPeril(const EmeaLiabilityPortInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityPortInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityPortInput& in) const;
    double rateExcessForTerm(const EmeaLiabilityPortInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityPortInput& in) const;
    double rateSurcharge(const EmeaLiabilityPortInput& in) const;
    double rateReserve(const EmeaLiabilityPortInput& in) const;
    double rateLevyByAge(const EmeaLiabilityPortInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilityPortInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
