# Emea2Fleet Statement

The nightly batch picks up open emea2fleet statement records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2fleet statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 12 |
| expiry date | date | 8 |
| created by | str | 12 |
| tax amount | dec | 13 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| vessel name | str | 40 |

Owner: Underwriting team.
