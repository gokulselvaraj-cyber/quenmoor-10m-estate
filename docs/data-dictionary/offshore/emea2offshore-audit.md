# Emea2Offshore Audit

The emea2offshore audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2offshore audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 10 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
