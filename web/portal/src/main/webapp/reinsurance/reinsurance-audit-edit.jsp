<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-audit-edit: reinsurance audit when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Audit" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-audit">
  <h1>Reinsurance Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Reinsurance ref</th>
      <th>Cancelled flag</th>
      <th>Gross weight kg</th>
      <th>Broker ref</th>
      <th>Port of discharge</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceAudit.auditNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAudit.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAudit.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceAudit.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-audit.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(reinsuranceAudit.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${reinsuranceAudit.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-audit.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAudit.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAudit.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceAudit.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-audit.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAudit.auditNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAudit.auditNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceAudit.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-audit.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(reinsuranceAudit.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${reinsuranceAudit.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-audit.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceAudit.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-audit.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceAudit.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-audit.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceAudit.contactEmail == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAudit.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceAudit.auditNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceAudit.auditNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceAudit.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-audit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceAudit.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-audit.treaty-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
