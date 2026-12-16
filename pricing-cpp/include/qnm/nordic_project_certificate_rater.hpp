// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project certificate inputs as supplied by the quoting front ends.
struct NordicProjectCertificateInput {
    std::string certificate_no{};
    std::string project_ref{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string settlement_date{};
    double gross_amount{};
    std::string effective_date{};
    double sum_insured{};
    std::string remarks{};
};

/// NordicProjectCertificateRater flags nordic project certificate for the claims handler queue.
class NordicProjectCertificateRater {
public:
    explicit NordicProjectCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectCertificateInput& in) const;
    double rateCommissionByClass(const NordicProjectCertificateInput& in) const;
    double rateDiscountForTerm(const NordicProjectCertificateInput& in) const;
    double rateCommissionByAge(const NordicProjectCertificateInput& in) const;
    double rateSurchargeForTerm(const NordicProjectCertificateInput& in) const;
    double rateDiscountForPeril(const NordicProjectCertificateInput& in) const;
    double rateSurchargeByAge(const NordicProjectCertificateInput& in) const;
    double rateCommissionForPeril(const NordicProjectCertificateInput& in) const;
    double rateLevyByRoute(const NordicProjectCertificateInput& in) const;
    double rateLevyByAge(const NordicProjectCertificateInput& in) const;
    double rateDiscountByAge(const NordicProjectCertificateInput& in) const;
    double rateReserveForTerm(const NordicProjectCertificateInput& in) const;
    double rateLoadingByClass(const NordicProjectCertificateInput& in) const;
    std::vector<std::string> validate(const NordicProjectCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
