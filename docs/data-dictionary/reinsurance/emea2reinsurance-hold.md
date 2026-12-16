# Emea2Reinsurance Hold

Underwriting authority limits apply to the emea2reinsurance hold; amounts above the limit go to a referral queue.
Every change to a emea2reinsurance hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 10 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| expiry date | date | 8 |
| lien flag | bool | 1 |

Owner: Underwriting team.
