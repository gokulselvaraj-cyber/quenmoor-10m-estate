      * ==================================================================
      * COPYBOOK : REFP075V - NORDIC1PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP075V.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(10).
           05  REFP-VOYAGE-REF            PIC X(16).
           05  REFP-CONTACT-EMAIL         PIC X(80).
           05  REFP-VESSEL-NAME           PIC X(40).
           05  REFP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFP-REMARKS               PIC X(120).
           05  REFP-PERIL-CODE            PIC X(4).
           05  REFP-STATUS-CODE           PIC X(3).
           05  REFP-FILLER          PIC X(35).
