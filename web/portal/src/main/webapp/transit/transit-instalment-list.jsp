<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-instalment-list: transit instalment for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Instalment" />
</jsp:include>
<div class="qnm-page qnm-transit-instalment">
  <h1>Transit Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Transit ref</th>
      <th>Quantity</th>
      <th>Tax amount</th>
      <th>Remarks</th>
      <th>Container count</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${transitInstalment.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitInstalment.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(transitInstalment.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(transitInstalment.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInstalment.cancelledFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="instalmentNo">Instalment no</label>
    <input type="text" id="instalmentNo" name="instalmentNo" value="${fn:escapeXml(transitInstalment.instalmentNo)}" />
    <span class="hint"><fmt:message key="hint.instalment-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="instalmentNo">Instalment no</label>
    <input type="text" id="instalmentNo" name="instalmentNo" value="${fn:escapeXml(transitInstalment.instalmentNo)}" />
    <span class="hint"><fmt:message key="hint.instalment-no" /></span>
  </div>
  <c:if test="${transitInstalment.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-instalment.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.priority.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.instalmentNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInstalment.voyageRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInstalment.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-instalment.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-instalment.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInstalment.transitRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitInstalment.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInstalment.remarks == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInstalment.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInstalment.voyageRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInstalment.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitInstalment.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(transitInstalment.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInstalment.transitRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitInstalment.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${transitInstalment.instalmentNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-instalment.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInstalment.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInstalment.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-instalment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-instalment.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInstalment.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitInstalment.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${transitInstalment.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.instalmentNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitInstalment.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
