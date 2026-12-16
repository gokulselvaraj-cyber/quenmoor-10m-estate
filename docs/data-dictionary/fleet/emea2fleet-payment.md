# Emea2Fleet Payment

The nightly batch picks up open emea2fleet payment records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2fleet payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 10 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Finance team.
