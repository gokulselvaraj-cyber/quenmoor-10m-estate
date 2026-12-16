<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-deductible-list: project deductible for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Deductible" />
</jsp:include>
<div class="qnm-page qnm-project-deductible">
  <h1>Project Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Project ref</th>
      <th>Broker ref</th>
      <th>Gross amount</th>
      <th>Vessel name</th>
      <th>Rate pct</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectDeductible.brokerRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDeductible.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectDeductible.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-deductible.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectDeductible.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectDeductible.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDeductible.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleNo">Deductible no</label>
    <input type="text" id="deductibleNo" name="deductibleNo" value="${fn:escapeXml(projectDeductible.deductibleNo)}" />
    <span class="hint"><fmt:message key="hint.deductible-no" /></span>
  </div>
  <c:if test="${projectDeductible.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-deductible.priority.notice" />
    </div>
  </c:if>
  <c:if test="${projectDeductible.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-deductible.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectDeductible.createdBy == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDeductible.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectDeductible.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-deductible.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${projectDeductible.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-deductible.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${projectDeductible.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-deductible.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(projectDeductible.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectDeductible.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectDeductible.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${projectDeductible.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-deductible.peril-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
