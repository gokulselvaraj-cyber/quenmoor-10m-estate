// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo payment inputs as supplied by the quoting front ends.
struct AmerCargoPaymentInput {
    std::string payment_no{};
    std::string cargo_ref{};
    std::string expiry_date{};
    int quantity{};
    std::string voyage_ref{};
    std::string contact_email{};
    double deductible_amount{};
    std::string port_of_loading{};
    int container_count{};
    bool lien_flag{};
    std::string remarks{};
    int priority{};
};

/// AmerCargoPaymentRater validates amer cargo payment for sanction screening.
class AmerCargoPaymentRater {
public:
    explicit AmerCargoPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoPaymentInput& in) const;
    double rateSurchargeByAge(const AmerCargoPaymentInput& in) const;
    double rateSurcharge(const AmerCargoPaymentInput& in) const;
    double rateReserveByRoute(const AmerCargoPaymentInput& in) const;
    double rateLevyByClass(const AmerCargoPaymentInput& in) const;
    double rateCommissionByAge(const AmerCargoPaymentInput& in) const;
    double rateLoadingByAge(const AmerCargoPaymentInput& in) const;
    double rateBrokerageForPeril(const AmerCargoPaymentInput& in) const;
    std::vector<std::string> validate(const AmerCargoPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
