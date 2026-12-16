<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-carrier-summary: project carrier before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Carrier" />
</jsp:include>
<div class="qnm-page qnm-project-carrier">
  <h1>Project Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Project ref</th>
      <th>Deductible amount</th>
      <th>Lien flag</th>
      <th>Voyage ref</th>
      <th>Currency code</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectCarrier.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectCarrier.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${projectCarrier.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-carrier.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectCarrier.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCarrier.currencyCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCarrier.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectCarrier.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCarrier.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCarrier.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-carrier.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCarrier.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCarrier.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(projectCarrier.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${projectCarrier.carrierNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCarrier.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCarrier.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCarrier.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-carrier.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCarrier.priority == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCarrier.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectCarrier.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCarrier.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(projectCarrier.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${projectCarrier.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-carrier.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectCarrier.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-carrier.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectCarrier.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-carrier.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCarrier.insuredName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCarrier.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(projectCarrier.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${projectCarrier.carrierNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectCarrier.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectCarrier.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(projectCarrier.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${projectCarrier.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-carrier.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${projectCarrier.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-carrier.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectCarrier.carrierNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCarrier.carrierNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectCarrier.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCarrier.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="carrierNo">Carrier no</label>
    <input type="text" id="carrierNo" name="carrierNo" value="${fn:escapeXml(projectCarrier.carrierNo)}" />
    <span class="hint"><fmt:message key="hint.carrier-no" /></span>
  </div>
  <c:if test="${projectCarrier.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-carrier.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(projectCarrier.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${projectCarrier.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-carrier.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(projectCarrier.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${projectCarrier.carrierNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectCarrier.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-carrier.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectCarrier.carrierNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectCarrier.carrierNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-carrier.carrier-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
