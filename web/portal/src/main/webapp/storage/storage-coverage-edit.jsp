<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-coverage-edit: storage coverage when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Coverage" />
</jsp:include>
<div class="qnm-page qnm-storage-coverage">
  <h1>Storage Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Storage ref</th>
      <th>Treaty ref</th>
      <th>Voyage ref</th>
      <th>Peril code</th>
      <th>Quantity</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageCoverage.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCoverage.perilCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCoverage.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCoverage.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCoverage.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-coverage.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCoverage.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-coverage.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCoverage.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-coverage.treaty-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
