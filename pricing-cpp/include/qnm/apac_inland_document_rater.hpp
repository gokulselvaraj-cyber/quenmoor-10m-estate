// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland document inputs as supplied by the quoting front ends.
struct ApacInlandDocumentInput {
    std::string document_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string cargo_class{};
    int priority{};
    std::string peril_code{};
    std::string currency_code{};
    double deductible_amount{};
    std::string contact_email{};
    int line_count{};
    bool approved_flag{};
};

/// ApacInlandDocumentRater loads apac inland document when the vessel changes flag.
class ApacInlandDocumentRater {
public:
    explicit ApacInlandDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandDocumentInput& in) const;
    double rateSurchargeByRoute(const ApacInlandDocumentInput& in) const;
    double rateExcessByAge(const ApacInlandDocumentInput& in) const;
    double rateCommissionByClass(const ApacInlandDocumentInput& in) const;
    double rateLevy(const ApacInlandDocumentInput& in) const;
    double rateCommission(const ApacInlandDocumentInput& in) const;
    double rateCommissionForTerm(const ApacInlandDocumentInput& in) const;
    double rateLevyByClass(const ApacInlandDocumentInput& in) const;
    double rateReserve(const ApacInlandDocumentInput& in) const;
    double rateBrokerageForTerm(const ApacInlandDocumentInput& in) const;
    double rateLevyForPeril(const ApacInlandDocumentInput& in) const;
    double rateLoadingForTerm(const ApacInlandDocumentInput& in) const;
    double rateBrokerageByClass(const ApacInlandDocumentInput& in) const;
    double rateExcessByRoute(const ApacInlandDocumentInput& in) const;
    double rateExcessByClass(const ApacInlandDocumentInput& in) const;
    std::vector<std::string> validate(const ApacInlandDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
