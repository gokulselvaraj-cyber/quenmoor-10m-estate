<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-slip-edit: reinsurance slip before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Slip" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-slip">
  <h1>Reinsurance Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Reinsurance ref</th>
      <th>Gross amount</th>
      <th>Peril code</th>
      <th>Cargo class</th>
      <th>Contact email</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceSlip.reinsuranceRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceSlip.cargoClass == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(reinsuranceSlip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${reinsuranceSlip.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(reinsuranceSlip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${reinsuranceSlip.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-slip.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(reinsuranceSlip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceSlip.grossAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSlip.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-slip.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.slipNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.slip-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(reinsuranceSlip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${reinsuranceSlip.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-slip.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceSlip.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${reinsuranceSlip.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-slip.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceSlip.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSlip.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceSlip.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSlip.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(reinsuranceSlip.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceSlip.perilCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSlip.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(reinsuranceSlip.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${reinsuranceSlip.slipNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceSlip.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${reinsuranceSlip.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(reinsuranceSlip.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${reinsuranceSlip.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-slip.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceSlip.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-slip.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceSlip.slipNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceSlip.cargoClass == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceSlip.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceSlip.slipNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-slip.slip-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
