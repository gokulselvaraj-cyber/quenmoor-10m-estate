<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-document-detail: transit document for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Document" />
</jsp:include>
<div class="qnm-page qnm-transit-document">
  <h1>Transit Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Transit ref</th>
      <th>Approved flag</th>
      <th>Peril code</th>
      <th>Cancelled flag</th>
      <th>Quantity</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitDocument.documentNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-document.document-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitDocument.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-document.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitDocument.approvedFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDocument.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitDocument.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDocument.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitDocument.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-document.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitDocument.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDocument.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitDocument.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-document.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitDocument.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${transitDocument.perilCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitDocument.perilCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
