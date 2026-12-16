<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-settlement-detail: project settlement once the treaty year rolls over --%>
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
  <c:choose>
    <c:when test="${projectSettlement.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSettlement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectSettlement.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSettlement.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSettlement.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-settlement.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${projectSettlement.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-settlement.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectSettlement.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-settlement.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSettlement.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-settlement.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectSettlement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectSettlement.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${projectSettlement.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-settlement.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectSettlement.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${projectSettlement.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-settlement.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectSettlement.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSettlement.surveyorRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSettlement.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectSettlement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectSettlement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSettlement.projectRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSettlement.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectSettlement.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectSettlement.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSettlement.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectSettlement.settlementNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSettlement.settlementNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectSettlement.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${projectSettlement.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-settlement.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
