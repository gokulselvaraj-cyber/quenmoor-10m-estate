<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-surveyor-list: inland surveyor when the vessel changes flag --%>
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
  <c:if test="${inlandSurveyor.surveyorNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSurveyor.remarks == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandSurveyor.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandSurveyor.quantity == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandSurveyor.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandSurveyor.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandSurveyor.treatyRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandSurveyor.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandSurveyor.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${inlandSurveyor.surveyorNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSurveyor.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandSurveyor.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${inlandSurveyor.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-surveyor.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSurveyor.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSurveyor.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandSurveyor.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandSurveyor.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-surveyor.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSurveyor.lienFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSurveyor.quantity == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSurveyor.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-surveyor.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandSurveyor.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandSurveyor.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandSurveyor.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSurveyor.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSurveyor.surveyorNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-surveyor.surveyor-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandSurveyor.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${inlandSurveyor.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-surveyor.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandSurveyor.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandSurveyor.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
