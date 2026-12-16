      * ==================================================================
      * COPYBOOK : CARF05O8 - APAC1FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF05O8.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(12).
           05  CARF-SETTLEMENT-DATE       PIC 9(8).
           05  CARF-SETTLEMENT-DATE-R REDEFINES CARF-SETTLEMENT-DATE.
               10  CARF-YYYY  PIC 9(4).
               10  CARF-MM    PIC 99.
               10  CARF-DD    PIC 99.
           05  CARF-APPROVED-FLAG         PIC X.
           05  CARF-PORT-OF-LOADING       PIC X(5).
           05  CARF-COUNTRY-CODE          PIC X(2).
           05  CARF-CREATED-TS            PIC X(26).
           05  CARF-CANCELLED-FLAG        PIC X.
           05  CARF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARF-FILLER          PIC X(24).
