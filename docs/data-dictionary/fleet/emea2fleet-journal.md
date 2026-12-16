# Emea2Fleet Journal

Underwriting authority limits apply to the emea2fleet journal; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2fleet journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 16 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
