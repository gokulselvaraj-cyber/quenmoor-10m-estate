// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet certificate inputs as supplied by the quoting front ends.
struct NordicFleetCertificateInput {
    std::string certificate_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string insured_name{};
    int quantity{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string currency_code{};
    int container_count{};
};

/// NordicFleetCertificateRater posts nordic fleet certificate so finance can reconcile.
class NordicFleetCertificateRater {
public:
    explicit NordicFleetCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetCertificateInput& in) const;
    double rateExcessForPeril(const NordicFleetCertificateInput& in) const;
    double rateBrokerageByAge(const NordicFleetCertificateInput& in) const;
    double rateLoading(const NordicFleetCertificateInput& in) const;
    double rateSurchargeByAge(const NordicFleetCertificateInput& in) const;
    double rateSurchargeByRoute(const NordicFleetCertificateInput& in) const;
    double rateDiscount(const NordicFleetCertificateInput& in) const;
    double rateLevyByRoute(const NordicFleetCertificateInput& in) const;
    double rateCommissionByAge(const NordicFleetCertificateInput& in) const;
    double rateBrokerage(const NordicFleetCertificateInput& in) const;
    double rateBrokerageByRoute(const NordicFleetCertificateInput& in) const;
    double rateBrokerageByClass(const NordicFleetCertificateInput& in) const;
    double rateExcessByAge(const NordicFleetCertificateInput& in) const;
    double rateDiscountForPeril(const NordicFleetCertificateInput& in) const;
    double rateDiscountForTerm(const NordicFleetCertificateInput& in) const;
    std::vector<std::string> validate(const NordicFleetCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
