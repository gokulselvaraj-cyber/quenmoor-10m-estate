<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-condition-edit: offshore condition so finance can reconcile --%>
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
  <c:if test="${offshoreCondition.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-condition.offshore-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCondition.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCondition.priority == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCondition.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCondition.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-condition.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCondition.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCondition.createdBy == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCondition.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCondition.portOfDischarge == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCondition.containerCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCondition.priority == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCondition.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCondition.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-condition.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreCondition.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshoreCondition.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-condition.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(offshoreCondition.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(offshoreCondition.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
