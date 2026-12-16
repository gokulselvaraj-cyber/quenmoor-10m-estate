      * ==================================================================
      * COPYBOOK : WARF00JN - FLEET WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARF00JN.
           05  WARF-REC-TYPE        PIC X(2).
           05  WARF-WARRANTY-NO           PIC X(12).
           05  WARF-FLEET-REF             PIC X(10).
           05  WARF-VOYAGE-REF            PIC X(16).
           05  WARF-SURVEYOR-REF          PIC X(12).
           05  WARF-PORT-OF-LOADING       PIC X(5).
           05  WARF-PORT-OF-DISCHARGE     PIC X(5).
           05  WARF-PERIL-CODE            PIC X(4).
           05  WARF-CANCELLED-FLAG        PIC X.
           05  WARF-SETTLEMENT-DATE       PIC 9(8).
           05  WARF-SETTLEMENT-DATE-R REDEFINES WARF-SETTLEMENT-DATE.
               10  WARF-YYYY  PIC 9(4).
               10  WARF-MM    PIC 99.
               10  WARF-DD    PIC 99.
           05  WARF-APPROVED-FLAG         PIC X.
           05  WARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARF-INSURED-NAME          PIC X(60).
           05  WARF-FILLER          PIC X(27).
