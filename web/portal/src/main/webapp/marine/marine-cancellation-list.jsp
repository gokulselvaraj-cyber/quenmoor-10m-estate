<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-cancellation-list: marine cancellation for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Cancellation" />
</jsp:include>
<div class="qnm-page qnm-marine-cancellation">
  <h1>Marine Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Marine ref</th>
      <th>Insured name</th>
      <th>Approved flag</th>
      <th>Voyage ref</th>
      <th>Cargo class</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineCancellation.netAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCancellation.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineCancellation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(marineCancellation.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCancellation.voyageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCancellation.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineCancellation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCancellation.cargoClass == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCancellation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCancellation.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-cancellation.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineCancellation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${marineCancellation.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cancellation.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineCancellation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${marineCancellation.cancellationNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCancellation.netAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCancellation.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCancellation.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-cancellation.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineCancellation.cancellationNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineCancellation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${marineCancellation.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cancellation.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineCancellation.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-cancellation.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineCancellation.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-cancellation.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
