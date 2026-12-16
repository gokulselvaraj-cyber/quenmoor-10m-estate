      * ==================================================================
      * COPYBOOK : CARF0408 - BALTIC FLEET CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARF0408.
           05  CARF-REC-TYPE        PIC X(2).
           05  CARF-CARRIER-NO            PIC X(12).
           05  CARF-FLEET-REF             PIC X(10).
           05  CARF-CARGO-CLASS           PIC X(4).
           05  CARF-LIEN-FLAG             PIC X.
           05  CARF-EXPIRY-DATE           PIC 9(8).
           05  CARF-EXPIRY-DATE-R REDEFINES CARF-EXPIRY-DATE.
               10  CARF-YYYY  PIC 9(4).
               10  CARF-MM    PIC 99.
               10  CARF-DD    PIC 99.
           05  CARF-APPROVED-FLAG         PIC X.
           05  CARF-VESSEL-NAME           PIC X(40).
           05  CARF-PORT-OF-LOADING       PIC X(5).
           05  CARF-PORT-OF-DISCHARGE     PIC X(5).
           05  CARF-UPDATED-TS            PIC X(26).
           05  CARF-INSURED-NAME          PIC X(60).
           05  CARF-REMARKS               PIC X(120).
           05  CARF-LINE-COUNT            PIC S9(9) COMP.
           05  CARF-FILLER          PIC X(24).
