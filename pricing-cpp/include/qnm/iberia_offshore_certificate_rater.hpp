// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore certificate inputs as supplied by the quoting front ends.
struct IberiaOffshoreCertificateInput {
    std::string certificate_no{};
    std::string offshore_ref{};
    double sum_insured{};
    bool cancelled_flag{};
    int container_count{};
    std::string effective_date{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string cargo_class{};
};

/// IberiaOffshoreCertificateRater re-rates iberia offshore certificate once the treaty year rolls over.
class IberiaOffshoreCertificateRater {
public:
    explicit IberiaOffshoreCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreCertificateInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreCertificateInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreCertificateInput& in) const;
    double rateDiscount(const IberiaOffshoreCertificateInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreCertificateInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreCertificateInput& in) const;
    double rateLevy(const IberiaOffshoreCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
