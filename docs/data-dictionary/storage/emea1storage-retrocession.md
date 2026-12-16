# Emea1Storage Retrocession

The nightly batch picks up open emea1storage retrocession records and carries them into the bordereau extract.
Every change to a emea1storage retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| storage ref | str | 16 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |

Owner: Claims team.
