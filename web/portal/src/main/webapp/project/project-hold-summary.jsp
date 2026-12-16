<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-hold-summary: project hold after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Hold" />
</jsp:include>
<div class="qnm-page qnm-project-hold">
  <h1>Project Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Project ref</th>
      <th>Settlement date</th>
      <th>Priority</th>
      <th>Line count</th>
      <th>Approved flag</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectHold.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-hold.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectHold.insuredName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectHold.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(projectHold.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${projectHold.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-hold.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectHold.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-hold.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectHold.vesselName == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectHold.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectHold.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectHold.insuredName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectHold.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectHold.holdNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectHold.holdNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectHold.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
