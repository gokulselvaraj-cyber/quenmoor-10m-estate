<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-surveyor-edit: inland surveyor when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Surveyor" />
</jsp:include>
<div class="qnm-page qnm-inland-surveyor">
  <h1>Inland Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Inland ref</th>
      <th>Lien flag</th>
      <th>Quantity</th>
      <th>Insured name</th>
      <th>Broker ref</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandSurveyor.treatyRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandSurveyor.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${inlandSurveyor.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-surveyor.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandSurveyor.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandSurveyor.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandSurveyor.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSurveyor.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-surveyor.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSurveyor.surveyorNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.surveyorNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(inlandSurveyor.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${inlandSurveyor.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSurveyor.inlandRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-surveyor.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSurveyor.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSurveyor.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-surveyor.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
