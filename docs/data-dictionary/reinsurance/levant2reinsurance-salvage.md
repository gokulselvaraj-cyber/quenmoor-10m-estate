# Levant2Reinsurance Salvage

The levant2reinsurance salvage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant2reinsurance salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 12 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| insured name | str | 60 |
| country code | code | 2 |

Owner: Claims team.
