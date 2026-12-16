# Levant Fleet Coverage

Underwriting authority limits apply to the levant fleet coverage; amounts above the limit go to a referral queue.
The nightly batch picks up open levant fleet coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| created by | str | 12 |
| remarks | str | 120 |

Owner: Reinsurance team.
