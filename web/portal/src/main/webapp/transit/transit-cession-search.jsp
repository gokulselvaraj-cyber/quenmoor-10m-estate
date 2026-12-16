<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-cession-search: transit cession when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Cession" />
</jsp:include>
<div class="qnm-page qnm-transit-cession">
  <h1>Transit Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Transit ref</th>
      <th>Cargo class</th>
      <th>Lien flag</th>
      <th>Created ts</th>
      <th>Deductible amount</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitCession.cessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCession.lienFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(transitCession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${transitCession.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-cession.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${transitCession.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-cession.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCession.cargoClass == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCession.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitCession.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${transitCession.cessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-cession.cession-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitCession.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${transitCession.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-cession.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitCession.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-cession.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitCession.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${transitCession.transitRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCession.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(transitCession.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${transitCession.cargoClass == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCession.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitCession.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${transitCession.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-cession.priority.notice" />
    </div>
  </c:if>
  <c:if test="${transitCession.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-cession.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${transitCession.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-cession.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${transitCession.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-cession.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCession.lienFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitCession.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-cession.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitCession.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-cession.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCession.lienFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCession.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitCession.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-cession.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitCession.cessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitCession.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-cession.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitCession.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitCession.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${transitCession.priority == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCession.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitCession.contactEmail == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCession.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
