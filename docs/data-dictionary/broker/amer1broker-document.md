# Amer1Broker Document

Underwriting authority limits apply to the amer1broker document; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1broker document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 10 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| container count | int | 5 |
| country code | code | 2 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Claims team.
