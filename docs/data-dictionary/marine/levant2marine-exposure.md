# Levant2Marine Exposure

Underwriting authority limits apply to the levant2marine exposure; amounts above the limit go to a referral queue.
Every change to a levant2marine exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| marine ref | str | 12 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
