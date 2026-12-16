# Levant2Storage Reserve

The nightly batch picks up open levant2storage reserve records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2storage reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 10 |
| country code | code | 2 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| created by | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Claims team.
