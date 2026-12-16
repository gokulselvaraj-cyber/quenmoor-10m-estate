<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-instalment-search: transit instalment so finance can reconcile --%>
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
  <c:if test="${transitInstalment.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.instalmentNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-instalment.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitInstalment.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitInstalment.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="instalmentNo">Instalment no</label>
    <input type="text" id="instalmentNo" name="instalmentNo" value="${fn:escapeXml(transitInstalment.instalmentNo)}" />
    <span class="hint"><fmt:message key="hint.instalment-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitInstalment.transitRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInstalment.instalmentNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-instalment.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitInstalment.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${transitInstalment.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-instalment.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInstalment.perilCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInstalment.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitInstalment.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-instalment.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${transitInstalment.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitInstalment.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${transitInstalment.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-instalment.cancelled-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
