<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-accumulation-list: offshore accumulation for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Accumulation" />
</jsp:include>
<div class="qnm-page qnm-offshore-accumulation">
  <h1>Offshore Accumulation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Accumulation no</th>
      <th>Offshore ref</th>
      <th>Cargo class</th>
      <th>Surveyor ref</th>
      <th>Lien flag</th>
      <th>Insured name</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreAccumulationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.accumulationNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreAccumulation.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(offshoreAccumulation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${offshoreAccumulation.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-accumulation.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(offshoreAccumulation.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${offshoreAccumulation.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-accumulation.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAccumulation.accumulationNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAccumulation.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-accumulation.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(offshoreAccumulation.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreAccumulation.statusCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreAccumulation.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreAccumulation.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-accumulation.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAccumulation.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-accumulation.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreAccumulation.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-accumulation.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(offshoreAccumulation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
