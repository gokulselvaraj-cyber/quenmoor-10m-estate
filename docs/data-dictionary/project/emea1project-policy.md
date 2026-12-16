# Emea1Project Policy

The nightly batch picks up open emea1project policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1project policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 10 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| container count | int | 5 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| remarks | str | 120 |

Owner: Claims team.
