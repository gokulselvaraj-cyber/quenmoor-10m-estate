# Gulf1Fleet Depot

The nightly batch picks up open gulf1fleet depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1fleet depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |
| insured name | str | 60 |
| settlement date | date | 8 |
| country code | code | 2 |
| container count | int | 5 |
| contact email | str | 80 |

Owner: Underwriting team.
