<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-cargo-claim-list: emea cargo claim for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Cargo Claim" />
</jsp:include>
<div class="qnm-page qnm-emea-cargo-claim">
  <h1>Emea Cargo Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Cargo ref</th>
      <th>Remarks</th>
      <th>Gross weight kg</th>
      <th>Contact email</th>
      <th>Cargo class</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaCargoClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaCargoClaim.approvedFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoClaim.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoClaim.claimNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoClaim.claimNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoClaim.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-claim.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoClaim.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoClaim.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaCargoClaim.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoClaim.vesselName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoClaim.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaCargoClaim.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${emeaCargoClaim.claimNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-claim.claim-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-claim.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaCargoClaim.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${emeaCargoClaim.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-claim.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-claim.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-claim.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoClaim.statusCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoClaim.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoClaim.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-claim.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-claim.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoClaim.cargoClass == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoClaim.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaCargoClaim.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${emeaCargoClaim.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-claim.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-claim.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-claim.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-claim.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoClaim.statusCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoClaim.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoClaim.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-claim.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-claim.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaCargoClaim.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${emeaCargoClaim.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-claim.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-claim.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoClaim.statusCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoClaim.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoClaim.claimNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-claim.claim-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoClaim.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoClaim.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaCargoClaim.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoClaim.vesselName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoClaim.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoClaim.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-claim.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-claim.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoClaim.claimNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-claim.claim-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
