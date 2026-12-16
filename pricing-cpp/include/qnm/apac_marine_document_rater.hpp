// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine document inputs as supplied by the quoting front ends.
struct ApacMarineDocumentInput {
    std::string document_no{};
    std::string marine_ref{};
    std::string remarks{};
    double net_amount{};
    std::string expiry_date{};
    double tax_amount{};
    std::string contact_email{};
    bool approved_flag{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string created_by{};
};

/// ApacMarineDocumentRater flags apac marine document before it reaches the ledger.
class ApacMarineDocumentRater {
public:
    explicit ApacMarineDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineDocumentInput& in) const;
    double rateLevy(const ApacMarineDocumentInput& in) const;
    double rateLevyByRoute(const ApacMarineDocumentInput& in) const;
    double rateLoadingForTerm(const ApacMarineDocumentInput& in) const;
    double rateExcessForPeril(const ApacMarineDocumentInput& in) const;
    double rateBrokerageByClass(const ApacMarineDocumentInput& in) const;
    double rateCommissionByClass(const ApacMarineDocumentInput& in) const;
    double rateDiscountForPeril(const ApacMarineDocumentInput& in) const;
    std::vector<std::string> validate(const ApacMarineDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
