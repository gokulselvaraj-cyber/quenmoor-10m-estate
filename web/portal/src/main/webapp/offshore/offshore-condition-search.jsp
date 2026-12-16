<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-condition-search: offshore condition ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Condition" />
</jsp:include>
<div class="qnm-page qnm-offshore-condition">
  <h1>Offshore Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Offshore ref</th>
      <th>Surveyor ref</th>
      <th>Created by</th>
      <th>Port of discharge</th>
      <th>Reserve amount</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(offshoreCondition.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreCondition.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${offshoreCondition.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-condition.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(offshoreCondition.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreCondition.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCondition.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCondition.conditionNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.conditionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCondition.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCondition.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-condition.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.conditionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-condition.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-condition.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCondition.conditionNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.conditionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCondition.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCondition.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(offshoreCondition.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${offshoreCondition.conditionNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-condition.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-condition.priority.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.conditionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-condition.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreCondition.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreCondition.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshoreCondition.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(offshoreCondition.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreCondition.createdBy == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreCondition.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${offshoreCondition.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-condition.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(offshoreCondition.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(offshoreCondition.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${offshoreCondition.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(offshoreCondition.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreCondition.surveyorRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCondition.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-condition.reserve-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
