// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance cancellation inputs as supplied by the quoting front ends.
struct ApacReinsuranceCancellationInput {
    std::string cancellation_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    int priority{};
    int line_count{};
    int quantity{};
};

/// ApacReinsuranceCancellationRater loads apac reinsurance cancellation for the monthly bordereau.
class ApacReinsuranceCancellationRater {
public:
    explicit ApacReinsuranceCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceCancellationInput& in) const;
    double rateReserveByRoute(const ApacReinsuranceCancellationInput& in) const;
    double rateDiscount(const ApacReinsuranceCancellationInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceCancellationInput& in) const;
    double rateDiscountByRoute(const ApacReinsuranceCancellationInput& in) const;
    double rateCommissionForPeril(const ApacReinsuranceCancellationInput& in) const;
    double rateExcessByAge(const ApacReinsuranceCancellationInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
