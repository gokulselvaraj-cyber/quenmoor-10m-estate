      * ==================================================================
      * COPYBOOK : RETM05BK - EMEA1MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM05BK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(12).
           05  RETM-TREATY-REF            PIC X(12).
           05  RETM-CARGO-CLASS           PIC X(4).
           05  RETM-COUNTRY-CODE          PIC X(2).
           05  RETM-CREATED-TS            PIC X(26).
           05  RETM-PRIORITY              PIC S9(9) COMP.
           05  RETM-PORT-OF-LOADING       PIC X(5).
           05  RETM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETM-VESSEL-NAME           PIC X(40).
           05  RETM-FILLER          PIC X(24).
