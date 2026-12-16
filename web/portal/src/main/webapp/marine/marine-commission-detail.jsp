<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-commission-detail: marine commission for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Commission" />
</jsp:include>
<div class="qnm-page qnm-marine-commission">
  <h1>Marine Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Marine ref</th>
      <th>Port of discharge</th>
      <th>Status code</th>
      <th>Net amount</th>
      <th>Remarks</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineCommission.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCommission.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCommission.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCommission.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marineCommission.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCommission.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCommission.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCommission.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-commission.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineCommission.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-commission.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineCommission.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-commission.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineCommission.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-commission.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCommission.portOfDischarge == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCommission.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="commissionNo">Commission no</label>
    <input type="text" id="commissionNo" name="commissionNo" value="${fn:escapeXml(marineCommission.commissionNo)}" />
    <span class="hint"><fmt:message key="hint.commission-no" /></span>
  </div>
  <c:if test="${marineCommission.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-commission.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineCommission.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-commission.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCommission.statusCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCommission.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCommission.marineRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCommission.marineRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
