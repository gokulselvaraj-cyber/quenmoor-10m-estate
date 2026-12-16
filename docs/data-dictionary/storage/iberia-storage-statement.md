# Iberia Storage Statement

The nightly batch picks up open iberia storage statement records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia storage statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |

Owner: Operations team.
