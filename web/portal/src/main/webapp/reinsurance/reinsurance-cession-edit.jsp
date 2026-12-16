<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-cession-edit: reinsurance cession when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Cession" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-cession">
  <h1>Reinsurance Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Reinsurance ref</th>
      <th>Country code</th>
      <th>Contact email</th>
      <th>Port of discharge</th>
      <th>Status code</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${reinsuranceCession.updatedTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCession.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(reinsuranceCession.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${reinsuranceCession.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-cession.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceCession.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(reinsuranceCession.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(reinsuranceCession.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${reinsuranceCession.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-cession.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(reinsuranceCession.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(reinsuranceCession.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCession.expiryDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCession.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCession.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-cession.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCession.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-cession.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(reinsuranceCession.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${reinsuranceCession.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-cession.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCession.createdTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCession.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCession.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-cession.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCession.updatedTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCession.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceCession.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCession.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceCession.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCession.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(reinsuranceCession.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(reinsuranceCession.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${reinsuranceCession.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-cession.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceCession.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCession.approvedFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCession.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(reinsuranceCession.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsuranceCession.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(reinsuranceCession.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(reinsuranceCession.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(reinsuranceCession.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCession.lineCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCession.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCession.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-cession.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
