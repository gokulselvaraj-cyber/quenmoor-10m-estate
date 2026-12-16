      * ==================================================================
      * COPYBOOK : AUDM01F8 - APAC MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM01F8.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(12).
           05  AUDM-VOYAGE-REF            PIC X(16).
           05  AUDM-CONTACT-EMAIL         PIC X(80).
           05  AUDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDM-BROKER-REF            PIC X(14).
           05  AUDM-PORT-OF-LOADING       PIC X(5).
           05  AUDM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDM-SURVEYOR-REF          PIC X(12).
           05  AUDM-FILLER          PIC X(36).
