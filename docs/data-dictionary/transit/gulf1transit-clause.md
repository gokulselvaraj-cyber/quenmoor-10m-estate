# Gulf1Transit Clause

Underwriting authority limits apply to the gulf1transit clause; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1transit clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Claims team.
