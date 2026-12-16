<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-settlement-list: project settlement when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Settlement" />
</jsp:include>
<div class="qnm-page qnm-project-settlement">
  <h1>Project Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Project ref</th>
      <th>Surveyor ref</th>
      <th>Sum insured</th>
      <th>Created ts</th>
      <th>Deductible amount</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectSettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectSettlement.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-settlement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectSettlement.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-settlement.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSettlement.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-settlement.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectSettlement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${projectSettlement.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-settlement.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectSettlement.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-settlement.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSettlement.grossAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSettlement.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectSettlement.projectRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSettlement.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSettlement.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-settlement.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSettlement.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSettlement.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSettlement.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-settlement.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSettlement.settlementNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSettlement.settlementNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
