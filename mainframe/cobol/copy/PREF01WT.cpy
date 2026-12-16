      * ==================================================================
      * COPYBOOK : PREF01WT - AMER FLEET PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREF01WT.
           05  PREF-REC-TYPE        PIC X(2).
           05  PREF-PREMIUM-NO            PIC X(12).
           05  PREF-FLEET-REF             PIC X(12).
           05  PREF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREF-CREATED-BY            PIC X(12).
           05  PREF-CREATED-TS            PIC X(26).
           05  PREF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREF-CONTACT-EMAIL         PIC X(80).
           05  PREF-LINE-COUNT            PIC S9(9) COMP.
           05  PREF-PERIL-CODE            PIC X(4).
           05  PREF-CURRENCY-CODE         PIC X(3).
           05  PREF-SURVEYOR-REF          PIC X(12).
           05  PREF-REMARKS               PIC X(120).
           05  PREF-QUANTITY              PIC S9(9) COMP.
           05  PREF-BROKER-REF            PIC X(14).
           05  PREF-FILLER          PIC X(21).
