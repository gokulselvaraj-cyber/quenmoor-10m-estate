      * ==================================================================
      * COPYBOOK : REFP07PV - IBERIA1PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP07PV.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(16).
           05  REFP-COUNTRY-CODE          PIC X(2).
           05  REFP-PRIORITY              PIC S9(9) COMP.
           05  REFP-LIEN-FLAG             PIC X.
           05  REFP-CURRENCY-CODE         PIC X(3).
           05  REFP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFP-PERIL-CODE            PIC X(4).
           05  REFP-CREATED-TS            PIC X(26).
           05  REFP-FILLER          PIC X(35).
