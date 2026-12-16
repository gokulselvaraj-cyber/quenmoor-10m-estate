<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-endorsement-summary: cargo endorsement after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Endorsement" />
</jsp:include>
<div class="qnm-page qnm-cargo-endorsement">
  <h1>Cargo Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Cargo ref</th>
      <th>Insured name</th>
      <th>Net amount</th>
      <th>Priority</th>
      <th>Cancelled flag</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${cargoEndorsement.cargoRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoEndorsement.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-endorsement.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.endorsementNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoEndorsement.treatyRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(cargoEndorsement.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${cargoEndorsement.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-endorsement.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-endorsement.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(cargoEndorsement.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${cargoEndorsement.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-endorsement.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoEndorsement.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoEndorsement.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-endorsement.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoEndorsement.insuredName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoEndorsement.netAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoEndorsement.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-endorsement.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-endorsement.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoEndorsement.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-endorsement.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoEndorsement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${cargoEndorsement.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-endorsement.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(cargoEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(cargoEndorsement.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoEndorsement.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoEndorsement.endorsementNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoEndorsement.endorsementNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
