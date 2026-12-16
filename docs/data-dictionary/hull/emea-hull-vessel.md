# Emea Hull Vessel

Underwriting authority limits apply to the emea hull vessel; amounts above the limit go to a referral queue.
The nightly batch picks up open emea hull vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |
| country code | code | 2 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Finance team.
