<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-reinsurance-treaty-list: emea reinsurance treaty after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Reinsurance Treaty" />
</jsp:include>
<div class="qnm-page qnm-emea-reinsurance-treaty">
  <h1>Emea Reinsurance Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Reinsurance ref</th>
      <th>Approved flag</th>
      <th>Updated ts</th>
      <th>Effective date</th>
      <th>Status code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaReinsuranceTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaReinsuranceTreaty.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaReinsuranceTreaty.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${emeaReinsuranceTreaty.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-treaty.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaReinsuranceTreaty.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaReinsuranceTreaty.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaReinsuranceTreaty.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${emeaReinsuranceTreaty.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-treaty.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceTreaty.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-treaty.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceTreaty.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-treaty.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceTreaty.reinsuranceRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceTreaty.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaReinsuranceTreaty.reinsuranceRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceTreaty.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaReinsuranceTreaty.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaReinsuranceTreaty.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceTreaty.deductibleAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceTreaty.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceTreaty.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-treaty.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceTreaty.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-treaty.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaReinsuranceTreaty.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceTreaty.priority == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceTreaty.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceTreaty.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-treaty.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceTreaty.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-treaty.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceTreaty.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-treaty.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceTreaty.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-treaty.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceTreaty.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-treaty.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaReinsuranceTreaty.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaReinsuranceTreaty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceTreaty.statusCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceTreaty.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaReinsuranceTreaty.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaReinsuranceTreaty.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
