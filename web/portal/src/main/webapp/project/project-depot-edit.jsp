<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-depot-edit: project depot when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Depot" />
</jsp:include>
<div class="qnm-page qnm-project-depot">
  <h1>Project Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Project ref</th>
      <th>Approved flag</th>
      <th>Net amount</th>
      <th>Reserve amount</th>
      <th>Peril code</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectDepot.depotNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-depot.depot-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(projectDepot.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectDepot.netAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(projectDepot.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${projectDepot.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-depot.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectDepot.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectDepot.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-depot.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectDepot.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-depot.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectDepot.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${projectDepot.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-depot.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectDepot.netAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectDepot.projectRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectDepot.depotNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectDepot.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-depot.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectDepot.depotNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-depot.depot-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectDepot.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-depot.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectDepot.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-depot.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectDepot.projectRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(projectDepot.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectDepot.projectRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectDepot.grossAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectDepot.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectDepot.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-depot.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectDepot.projectRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectDepot.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectDepot.depotNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectDepot.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-depot.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectDepot.approvedFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
