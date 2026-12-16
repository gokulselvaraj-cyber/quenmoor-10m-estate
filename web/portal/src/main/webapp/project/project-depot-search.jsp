<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-depot-search: project depot before it reaches the ledger --%>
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
  <c:if test="${projectDepot.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-depot.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectDepot.netAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectDepot.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(projectDepot.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectDepot.depotNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectDepot.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${projectDepot.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-depot.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectDepot.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-depot.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectDepot.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-depot.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="depotNo">Depot no</label>
    <input type="text" id="depotNo" name="depotNo" value="${fn:escapeXml(projectDepot.depotNo)}" />
    <span class="hint"><fmt:message key="hint.depot-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectDepot.projectRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectDepot.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectDepot.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-depot.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectDepot.depotNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-depot.depot-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectDepot.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-depot.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectDepot.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${projectDepot.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-depot.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(projectDepot.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
