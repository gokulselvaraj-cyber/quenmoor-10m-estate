<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-reinsurance-condition-list: emea reinsurance condition when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Reinsurance Condition" />
</jsp:include>
<div class="qnm-page qnm-emea-reinsurance-condition">
  <h1>Emea Reinsurance Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Reinsurance ref</th>
      <th>Effective date</th>
      <th>Deductible amount</th>
      <th>Line count</th>
      <th>Peril code</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaReinsuranceConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(emeaReinsuranceCondition.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceCondition.surveyorRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceCondition.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaReinsuranceCondition.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaReinsuranceCondition.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-condition.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCondition.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-condition.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaReinsuranceCondition.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${emeaReinsuranceCondition.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-condition.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCondition.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-condition.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceCondition.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceCondition.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaReinsuranceCondition.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceCondition.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceCondition.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-condition.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaReinsuranceCondition.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceCondition.lineCount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceCondition.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceCondition.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-condition.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCondition.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-condition.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaReinsuranceCondition.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaReinsuranceCondition.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-condition.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCondition.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-condition.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCondition.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-condition.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceCondition.priority == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceCondition.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceCondition.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-condition.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceCondition.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-condition.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceCondition.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceCondition.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceCondition.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-condition.reinsurance-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
