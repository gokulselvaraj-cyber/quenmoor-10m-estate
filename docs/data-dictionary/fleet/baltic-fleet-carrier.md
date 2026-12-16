# Baltic Fleet Carrier

The nightly batch picks up open baltic fleet carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic fleet carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 10 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| remarks | str | 120 |
| line count | int | 5 |

Owner: Reinsurance team.
