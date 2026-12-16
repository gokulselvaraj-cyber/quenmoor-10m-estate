# Emea2Broker Condition

The nightly batch picks up open emea2broker condition records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2broker condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 16 |
| line count | int | 5 |
| gross amount | dec | 15 |
| status code | code | 3 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
