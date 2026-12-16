      * ==================================================================
      * COPYBOOK : REFL06NJ - AMER1LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL06NJ.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(16).
           05  REFL-PERIL-CODE            PIC X(4).
           05  REFL-BROKER-REF            PIC X(14).
           05  REFL-VESSEL-NAME           PIC X(40).
           05  REFL-PRIORITY              PIC S9(9) COMP.
           05  REFL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFL-CONTACT-EMAIL         PIC X(80).
           05  REFL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-FILLER          PIC X(23).
