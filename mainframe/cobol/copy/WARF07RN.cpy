      * ==================================================================
      * COPYBOOK : WARF07RN - IBERIA1FLEET WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARF07RN.
           05  WARF-REC-TYPE        PIC X(2).
           05  WARF-WARRANTY-NO           PIC X(12).
           05  WARF-FLEET-REF             PIC X(16).
           05  WARF-COUNTRY-CODE          PIC X(2).
           05  WARF-VESSEL-NAME           PIC X(40).
           05  WARF-CREATED-BY            PIC X(12).
           05  WARF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARF-EFFECTIVE-DATE        PIC 9(8).
           05  WARF-EFFECTIVE-DATE-R REDEFINES WARF-EFFECTIVE-DATE.
               10  WARF-YYYY  PIC 9(4).
               10  WARF-MM    PIC 99.
               10  WARF-DD    PIC 99.
           05  WARF-PORT-OF-LOADING       PIC X(5).
           05  WARF-APPROVED-FLAG         PIC X.
           05  WARF-SURVEYOR-REF          PIC X(12).
           05  WARF-CREATED-TS            PIC X(26).
           05  WARF-PORT-OF-DISCHARGE     PIC X(5).
           05  WARF-FILLER          PIC X(27).
