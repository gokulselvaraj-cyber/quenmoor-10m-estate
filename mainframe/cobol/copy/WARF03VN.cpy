      * ==================================================================
      * COPYBOOK : WARF03VN - GULF FLEET WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARF03VN.
           05  WARF-REC-TYPE        PIC X(2).
           05  WARF-WARRANTY-NO           PIC X(12).
           05  WARF-FLEET-REF             PIC X(16).
           05  WARF-PERIL-CODE            PIC X(4).
           05  WARF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARF-CREATED-TS            PIC X(26).
           05  WARF-BROKER-REF            PIC X(14).
           05  WARF-COUNTRY-CODE          PIC X(2).
           05  WARF-APPROVED-FLAG         PIC X.
           05  WARF-TREATY-REF            PIC X(12).
           05  WARF-CANCELLED-FLAG        PIC X.
           05  WARF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARF-PORT-OF-LOADING       PIC X(5).
           05  WARF-FILLER          PIC X(27).
